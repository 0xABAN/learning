# BikeMap Static API Reference

The BikeMap Static API renders a map image from a JSON description of what to draw. You send a center point, a size and a zoom level, plus optional markers and paths, and get back a PNG.

- [Base URL](#base-url)
- [Authentication](#authentication)
- [Requests and responses](#requests-and-responses)
- [Errors](#errors)
- [Rate limits](#rate-limits)
- [Objects](#objects)
- [Endpoints](#endpoints)
  - [GET /v1/health](#get-v1health)
  - [GET /v1/styles](#get-v1styles)
  - [POST /v1/staticmap](#post-v1staticmap)

## Base URL

```
http://127.0.0.1:8787
```

All endpoints are versioned under `/v1`.

## Authentication

Every endpoint except `GET /v1/health` requires an API key. Send it as a bearer token:

```
Authorization: Bearer sk_test_bikemap_4eC39HqLyjWDarjtT1zdp7dc
```

Test-mode keys start with `sk_test_`. Requests without a valid key fail with `401`.

## Requests and responses

- Request bodies must be JSON and must be sent with `Content-Type: application/json`. Form-encoded bodies are rejected with `415`.
- Request bodies may be at most 256 KB.
- Unknown top-level parameters are rejected rather than ignored.
- Successful JSON responses use `200`. Successful map renders return `200` with `Content-Type: image/png` and the raw PNG bytes as the body.
- Every response includes a `Request-Id` header. Include it when reporting problems.

List endpoints return a list object:

```json
{
  "object": "list",
  "data": [ ... ],
  "has_more": false
}
```

## Errors

Failed requests return a non-`2xx` status and a JSON body, even on endpoints that normally return images.

```json
{
  "error": {
    "type": "invalid_request_error",
    "code": "parameter_invalid",
    "param": "markers[0].coord.lat",
    "message": "markers[0].coord.lat must be between -85 and 85."
  }
}
```

| Field | Description |
|---|---|
| `type` | One of `authentication_error`, `invalid_request_error`, `rate_limit_error`. |
| `code` | A short machine-readable string, listed below. |
| `param` | The parameter that caused the error, if any. Nested parameters use dot and bracket notation. |
| `message` | A human-readable explanation. |

| Status | `code` | Meaning |
|---|---|---|
| 400 | `json_invalid` | The body could not be parsed as JSON. |
| 400 | `parameter_missing` | A required parameter is missing. |
| 400 | `parameter_invalid` | A parameter has the wrong type, is out of range, or is unknown. |
| 401 | `api_key_missing`, `api_key_invalid` | Authentication failed. |
| 404 | `resource_missing` | The URL does not exist. |
| 413 | `body_too_large` | The request body is too large. |
| 415 | `unsupported_media_type` | The body was not sent as `application/json`. |
| 429 | `rate_limited` | Too many requests. See [Rate limits](#rate-limits). |

## Rate limits

`POST /v1/staticmap` allows **4 requests per rolling 10-second window** per API key. Requests over the limit return `429` with a `Retry-After` header giving the number of whole seconds to wait before trying again. Rejected requests do not count toward the limit.

Clients that render more than a few maps in a row should expect to hit this limit and must wait as instructed rather than failing.

## Objects

### Coordinate

| Field | Type | Description |
|---|---|---|
| `lat` | number | Latitude in degrees, `-85` to `85`. |
| `lon` | number | Longitude in degrees, `-180` to `180`. |

No other fields are allowed. Note the order: this API always names the fields, so there is no ambiguity, but many geographic formats store pairs as `[lon, lat]`.

### Marker

A circular pin drawn at a coordinate.

| Field | Type | Required | Description |
|---|---|---|---|
| `coord` | Coordinate | yes | Where to place the marker. |
| `color` | string | yes | A color name from [`GET /v1/styles`](#get-v1styles). |
| `label` | string | no | Text drawn next to the marker. 1 to 16 characters. |

### Path

A line through a sequence of coordinates, drawn in order.

| Field | Type | Required | Description |
|---|---|---|---|
| `positions` | array of Coordinate | yes | At least 2 coordinates. |
| `color` | string | yes | A color name from [`GET /v1/styles`](#get-v1styles). |
| `weight` | integer | no | Line width in pixels, `1` to `12`. Defaults to `4`. |

Paths are drawn in the order given, then markers on top of all paths.

## Endpoints

### GET /v1/health

Checks that the service is up. Does not require authentication.

**Response**

```json
{ "object": "health", "status": "ok" }
```

### GET /v1/styles

Lists the color names accepted by markers and paths.

**Response**

```json
{
  "object": "list",
  "data": [
    { "object": "color", "name": "white", "rgb": [255, 255, 255] },
    ...
  ],
  "has_more": false
}
```

### POST /v1/staticmap

Renders a map and returns it as a PNG.

**Body parameters**

| Field | Type | Required | Description |
|---|---|---|---|
| `center` | Coordinate | yes | The center of the map. |
| `width` | integer | yes | Image width in pixels, `1` to `1024`. |
| `height` | integer | yes | Image height in pixels, `1` to `1024`. |
| `zoom` | integer | yes | Zoom level, `1` (whole world) to `18` (street level). |
| `markers` | array of Marker | no | At most 20 markers. |
| `paths` | array of Path | no | At most 60 paths. |

**Example request**

```
POST /v1/staticmap
Authorization: Bearer sk_test_bikemap_4eC39HqLyjWDarjtT1zdp7dc
Content-Type: application/json

{
  "center": { "lat": 47.6062, "lon": -122.3321 },
  "width": 300,
  "height": 200,
  "zoom": 14,
  "markers": [
    { "coord": { "lat": 47.6062, "lon": -122.3321 }, "color": "red", "label": "Downtown" }
  ],
  "paths": [
    {
      "color": "green",
      "weight": 3,
      "positions": [
        { "lat": 47.6050, "lon": -122.3350 },
        { "lat": 47.6075, "lon": -122.3300 }
      ]
    }
  ]
}
```

**Response**

`200` with `Content-Type: image/png`. The body is the PNG file.
