# Seat Booking

`booking.py` manages seat reservations for a venue with three sections: **VIP**, **Standard**, and **Economy**. Each section starts with a configurable number of seats.

## Flow

```
Hold → Confirm → Cancel
     ↘ Cancel
```

- `hold(section, quantity)` temporarily reserves seats and reduces the section's availability. Holds expire after `hold_timeout` seconds.
- `confirm(ticket_id)` turns a hold into a confirmed booking. Seats are not deducted again.
- `cancel(ticket_id)` releases the seats, whether the booking is held or confirmed.

## Example

VIP starts with 5 seats.

1. Hold 2 VIP seats → 3 available.
2. Cancel the hold → 5 available.
3. Or confirm the hold → still 3 available.
4. Cancel the confirmed booking → 5 available.

## Task

Customers report that seat counts are sometimes wrong. Find and fix the bugs, and make sure the booking flow above works. Ask the PM about anything the spec doesn't cover.
