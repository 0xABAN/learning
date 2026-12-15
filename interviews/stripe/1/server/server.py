import io
import json
import math
import time
import uuid
from collections import defaultdict, deque
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

from PIL import Image, ImageDraw, ImageFont

HOST, PORT = "127.0.0.1", 8787
API_KEY = "sk_test_bikemap_4eC39HqLyjWDarjtT1zdp7dc"

RATE_LIMIT_REQUESTS = 4
RATE_LIMIT_WINDOW_SECONDS = 10

COLORS = {
    "white": (255, 255, 255),
    "black": (20, 20, 20),
    "blue": (30, 90, 220),
    "brown": (140, 85, 40),
    "red": (215, 40, 40),
    "green": (40, 160, 70),
    "orange": (240, 140, 20),
    "gray": (130, 130, 130),
}

MAX_WIDTH, MAX_HEIGHT = 1024, 1024
MIN_ZOOM, MAX_ZOOM = 1, 18
MAX_MARKERS = 20
MAX_PATHS = 60
MAX_LABEL_LENGTH = 16
MAX_BODY_BYTES = 256 * 1024

request_log: dict[str, deque] = defaultdict(deque)


class ApiError(Exception):
    def __init__(self, status, error_type, code, message, param=None, headers=None):
        self.status = status
        self.body = {"error": {"type": error_type, "code": code, "message": message}}
        if param is not None:
            self.body["error"]["param"] = param
        self.headers = headers or {}


def invalid(param, message):
    return ApiError(400, "invalid_request_error", "parameter_invalid", message, param)


def missing(param):
    return ApiError(400, "invalid_request_error", "parameter_missing", f"Missing required param: {param}.", param)


def require(obj, key, prefix):
    param = f"{prefix}.{key}" if prefix else key
    if key not in obj:
        raise missing(param)
    return obj[key], param


def check_number(value, param, low, high):
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        raise invalid(param, f"{param} must be a number.")
    if not low <= value <= high:
        raise invalid(param, f"{param} must be between {low} and {high}.")


def check_integer(value, param, low, high):
    if isinstance(value, bool) or not isinstance(value, int):
        raise invalid(param, f"{param} must be an integer.")
    if not low <= value <= high:
        raise invalid(param, f"{param} must be between {low} and {high}.")


def check_coord(coord, param):
    if not isinstance(coord, dict):
        raise invalid(param, f"{param} must be an object with lat and lon.")

    unknown = set(coord) - {"lat", "lon"}
    if unknown:
        raise invalid(param, f"Unknown field {sorted(unknown)[0]!r} in {param}.")

    lat, lat_param = require(coord, "lat", param)
    lon, lon_param = require(coord, "lon", param)
    check_number(lat, lat_param, -85, 85)
    check_number(lon, lon_param, -180, 180)


def check_color(color, param):
    if color not in COLORS:
        raise invalid(param, f"Unsupported color {color!r}. See GET /v1/styles.")


def validate(body):
    if not isinstance(body, dict):
        raise invalid(None, "Request body must be a JSON object.")

    center, center_param = require(body, "center", "")
    check_coord(center, center_param)

    width, width_param = require(body, "width", "")
    height, height_param = require(body, "height", "")
    zoom, zoom_param = require(body, "zoom", "")
    check_integer(width, width_param, 1, MAX_WIDTH)
    check_integer(height, height_param, 1, MAX_HEIGHT)
    check_integer(zoom, zoom_param, MIN_ZOOM, MAX_ZOOM)

    unknown = set(body) - {"center", "width", "height", "zoom", "markers", "paths"}
    if unknown:
        name = sorted(unknown)[0]
        raise invalid(name, f"Received unknown parameter: {name}.")

    markers = body.get("markers", [])
    if not isinstance(markers, list):
        raise invalid("markers", "markers must be an array.")
    if len(markers) > MAX_MARKERS:
        raise invalid("markers", f"At most {MAX_MARKERS} markers are allowed per map.")

    for i, marker in enumerate(markers):
        prefix = f"markers[{i}]"
        if not isinstance(marker, dict):
            raise invalid(prefix, f"{prefix} must be an object.")

        coord, coord_param = require(marker, "coord", prefix)
        check_coord(coord, coord_param)

        color, color_param = require(marker, "color", prefix)
        check_color(color, color_param)

        label = marker.get("label")
        if label is not None:
            if not isinstance(label, str) or not label:
                raise invalid(f"{prefix}.label", f"{prefix}.label must be a non-empty string.")
            if len(label) > MAX_LABEL_LENGTH:
                raise invalid(
                    f"{prefix}.label",
                    f"{prefix}.label must be at most {MAX_LABEL_LENGTH} characters.",
                )

    paths = body.get("paths", [])
    if not isinstance(paths, list):
        raise invalid("paths", "paths must be an array.")
    if len(paths) > MAX_PATHS:
        raise invalid("paths", f"At most {MAX_PATHS} paths are allowed per map.")

    for i, path in enumerate(paths):
        prefix = f"paths[{i}]"
        if not isinstance(path, dict):
            raise invalid(prefix, f"{prefix} must be an object.")

        color, color_param = require(path, "color", prefix)
        check_color(color, color_param)

        positions, positions_param = require(path, "positions", prefix)
        if not isinstance(positions, list) or len(positions) < 2:
            raise invalid(positions_param, f"{positions_param} must be an array of at least 2 coordinates.")

        for j, coord in enumerate(positions):
            check_coord(coord, f"{positions_param}[{j}]")

        weight = path.get("weight", 4)
        check_integer(weight, f"{prefix}.weight", 1, 12)


def project(lat, lon, zoom):
    scale = 256 * 2**zoom
    x = (lon + 180) / 360 * scale
    sin_lat = math.sin(math.radians(lat))
    y = (0.5 - math.log((1 + sin_lat) / (1 - sin_lat)) / (4 * math.pi)) * scale
    return x, y


def render(body):
    width, height, zoom = body["width"], body["height"], body["zoom"]
    center_x, center_y = project(body["center"]["lat"], body["center"]["lon"], zoom)

    def to_pixel(coord):
        x, y = project(coord["lat"], coord["lon"], zoom)
        return x - center_x + width / 2, y - center_y + height / 2

    image = Image.new("RGB", (width, height), (236, 232, 222))
    draw = ImageDraw.Draw(image)

    grid = 64
    for x in range(-int(center_x) % grid, width, grid):
        draw.line([(x, 0), (x, height)], fill=(222, 217, 205))
    for y in range(-int(center_y) % grid, height, grid):
        draw.line([(0, y), (width, y)], fill=(222, 217, 205))

    for path in body.get("paths", []):
        points = [to_pixel(c) for c in path["positions"]]
        draw.line(points, fill=COLORS[path["color"]], width=path.get("weight", 4), joint="curve")

    font = ImageFont.load_default()
    for marker in body.get("markers", []):
        x, y = to_pixel(marker["coord"])
        draw.ellipse([x - 7, y - 7, x + 7, y + 7], fill=COLORS[marker["color"]], outline=(0, 0, 0), width=2)
        if marker.get("label"):
            draw.text((x + 10, y - 6), marker["label"], fill=(0, 0, 0), font=font, stroke_width=2, stroke_fill=(255, 255, 255))

    buffer = io.BytesIO()
    image.save(buffer, format="PNG")
    return buffer.getvalue()


def check_rate_limit(api_key):
    now = time.monotonic()
    log = request_log[api_key]

    while log and now - log[0] >= RATE_LIMIT_WINDOW_SECONDS:
        log.popleft()

    if len(log) >= RATE_LIMIT_REQUESTS:
        retry_after = math.ceil(RATE_LIMIT_WINDOW_SECONDS - (now - log[0]))
        raise ApiError(
            429,
            "rate_limit_error",
            "rate_limited",
            "Too many requests. Retry after the number of seconds in the Retry-After header.",
            headers={"Retry-After": str(retry_after)},
        )

    log.append(now)


class Handler(BaseHTTPRequestHandler):
    server_version = "BikeMapStatic/1.4"

    def do_GET(self):
        self.handle_request(self.route_get)

    def do_POST(self):
        self.handle_request(self.route_post)

    def handle_request(self, route):
        self.request_id = "req_" + uuid.uuid4().hex[:14]
        try:
            route()
        except ApiError as error:
            self.send_json(error.status, error.body, error.headers)

    def authenticate(self):
        header = self.headers.get("Authorization", "")
        if not header:
            raise ApiError(401, "authentication_error", "api_key_missing", "No API key provided. Use the Authorization header.")
        if not header.startswith("Bearer "):
            raise ApiError(401, "authentication_error", "api_key_invalid", "Authorization header must use the Bearer scheme.")
        if header.removeprefix("Bearer ") != API_KEY:
            raise ApiError(401, "authentication_error", "api_key_invalid", "Invalid API key provided.")
        return API_KEY

    def route_get(self):
        if self.path == "/v1/health":
            self.send_json(200, {"object": "health", "status": "ok"})
            return

        if self.path == "/v1/styles":
            self.authenticate()
            colors = [{"object": "color", "name": name, "rgb": list(rgb)} for name, rgb in COLORS.items()]
            self.send_json(200, {"object": "list", "data": colors, "has_more": False})
            return

        raise ApiError(404, "invalid_request_error", "resource_missing", f"Unrecognized request URL (GET: {self.path}).")

    def route_post(self):
        if self.path != "/v1/staticmap":
            raise ApiError(404, "invalid_request_error", "resource_missing", f"Unrecognized request URL (POST: {self.path}).")

        api_key = self.authenticate()
        check_rate_limit(api_key)

        content_type = self.headers.get("Content-Type", "").split(";")[0].strip()
        if content_type != "application/json":
            raise ApiError(
                415,
                "invalid_request_error",
                "unsupported_media_type",
                f"Content-Type must be application/json, got {content_type or 'nothing'}.",
            )

        length = int(self.headers.get("Content-Length") or 0)
        if length > MAX_BODY_BYTES:
            raise ApiError(413, "invalid_request_error", "body_too_large", f"Request body must be at most {MAX_BODY_BYTES} bytes.")

        try:
            body = json.loads(self.rfile.read(length) or b"null")
        except json.JSONDecodeError as error:
            raise ApiError(400, "invalid_request_error", "json_invalid", f"Request body is not valid JSON: {error}.")

        validate(body)
        self.send_bytes(200, render(body), "image/png")

    def send_json(self, status, body, headers=None):
        self.send_bytes(status, json.dumps(body, indent=2).encode(), "application/json", headers)

    def send_bytes(self, status, payload, content_type, headers=None):
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(payload)))
        self.send_header("Request-Id", self.request_id)
        for name, value in (headers or {}).items():
            self.send_header(name, value)
        self.end_headers()
        self.wfile.write(payload)


if __name__ == "__main__":
    print(f"BikeMap Static API listening on http://{HOST}:{PORT}")
    ThreadingHTTPServer((HOST, PORT), Handler).serve_forever()
