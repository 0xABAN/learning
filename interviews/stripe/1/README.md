# BikeMap

## Background

One of our engineers records their commute with a bike computer and wants to turn the recordings into map images. We use an external rendering service, the **BikeMap Static API**, to draw the maps. Its reference documentation is in `docs/staticmap.md`.

`bikemap.py` is a small script a teammate started. It loads files from `data/` and can already reach the API's health check. Build on it.

## Setup

```sh
pip install requests pillow
python3 server/server.py      # leave running in its own terminal
python3 bikemap.py            # should print {'object': 'health', 'status': 'ok'}
```

Treat the server as a remote service you don't own. Learn how it behaves from the documentation and its responses, not by reading `server/`.

## Files

| File | Contents |
|---|---|
| `data/ride-simple.json` | A recorded ride in GeoJSON. |
| `data/staticmap_example.json` | The map settings we use for ride overviews. |
| `data/landmarks.json` | Places along the commute. |
| `docs/staticmap.md` | BikeMap Static API reference. |

## Rules

- 60 minutes. Work through the parts in order; each builds on the previous one.
- Write all your code in `bikemap.py`. Keep earlier parts working as you extend it.
- Google and official library docs are fine. No AI assistants.
- Run your code after every change and talk through what you are doing.
- Open each saved image yourself to check it.

## Part 1: Read the ride

Read `data/ride-simple.json` and print the first ten coordinates of the ride, one per line, as `latitude, longitude`.

## Part 2: Render a map

Send a request to the BikeMap Static API to render a map using the center, width, height and zoom from `data/staticmap_example.json`. Save the image to `bikemap2.png`.

## Part 3: Draw the ride

Draw the whole ride on the map, using the same map settings as Part 2.

- Put a `white` marker labeled `Start` at the first coordinate.
- Put a `blue` marker labeled `Stripe` at the last coordinate.
- Draw the route as a series of connected paths. The first ten line segments between coordinates are `blue`, the next ten are `brown`, and so on, alternating until every coordinate is used.

Save the image to `bikemap3.png`.

## Part 4: Landmarks

For each landmark in `data/landmarks.json`, find the point on the ride that is closest to it. Print one line per landmark with its name and the distance to that point in meters, rounded to the nearest meter.

Then extend the Part 3 map:

- Put a `red` marker at each landmark, labeled with its name.
- Draw a `gray` path from each landmark to its closest ride point.

Save the image to `bikemap4.png`.

## Part 5: Landmark close-ups

Render one close-up map per landmark, `300` by `300` pixels at zoom `15`, centered on the landmark. Each close-up shows the ride, the landmark's marker and its gray connector, styled as in Part 4.

Save them as `closeups/<landmark id>.png`. Rendering all of them must succeed in one run of the script.
