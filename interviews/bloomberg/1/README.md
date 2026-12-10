# Seat Booking Service

## Background

Our events team runs ticket sales for a mid-sized venue. The venue has three seating sections:

| Section  | Default capacity |
|----------|------------------|
| VIP      | 5                |
| Standard | 20               |
| Economy  | 50               |

Capacities are configurable per event when the `Booking` object is created.

When a customer picks seats on the website, we don't sell them right away. We first put the seats **on hold** while the customer enters payment details. If they pay, the hold is **confirmed**. If they leave, or take too long, the seats go back on sale so other customers can buy them.

`booking.py` holds the core reservation logic. It was written quickly before last season and has had several patches since. The original author has left the team.

## Booking lifecycle

```
Hold → Confirm → Cancel
     ↘ Cancel
```

Every reservation gets a `ticket_id` when it is first held. All later operations refer to that ID.

### `hold(section, quantity) -> ticket_id`

Temporarily reserves `quantity` seats in `section`.

- Reduces the section's available seats by `quantity`.
- Fails if the section doesn't exist or doesn't have enough seats.
- A hold lasts for `hold_timeout` seconds (default 300, i.e. 5 minutes). After that it expires and its seats return to the section.

### `confirm(ticket_id) -> ticket_id`

Turns an existing hold into a confirmed booking.

- Seats were already taken off at hold time, so confirming must **not** change availability.
- A hold that has expired can't be confirmed.

### `cancel(ticket_id) -> ticket_id`

Releases a reservation.

- Works on both held and confirmed reservations.
- Returns the reserved seats to the section.

### `status(ticket_id) -> str`

Returns the current state of a reservation: `"held"`, `"confirmed"`, `"cancelled"`, or `"expired"`.

### `seats_available(section) -> int`

Returns how many seats in the section can currently be held.

## Example

The VIP section starts with 5 seats.

1. A customer holds 2 VIP seats → **3** available.
2. If they cancel the hold → **5** available.
3. If instead they confirm the hold → still **3** available.
4. If they later cancel the confirmed booking → **5** available.

## Reported issues

Support has passed along the following complaints from the last few event launches:

- "The website said VIP was sold out, but the venue had empty VIP seats on the night."
- "Economy showed more seats available than the venue actually has."
- "I paid for my seats, but at the door I was told my booking didn't exist."
- Some customers report holds disappearing almost immediately after they were placed.

We haven't been able to reproduce these reliably.

## Your task

1. Read through `booking.py` and explain how it works.
2. Find and fix the bugs behind the reported issues. Keep the lifecycle above intact.
3. Show that your fixes work, using whatever tests or scripts you think are appropriate.
4. Point out any behaviour the spec above doesn't define. Check with us (the PM) before deciding how it should work.

You may use the AI assistant however you like. Please talk through your thinking as you go.

## Out of scope

- Payments, user accounts, and seat numbers (we only track counts).
- Persistence. Everything stays in memory for now.
- Concurrency. Assume one request is processed at a time.
