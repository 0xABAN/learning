import time
import uuid


class BookingError(Exception):
    pass


class Booking:
    def __init__(self, vip=5, standard=20, economy=50, hold_timeout=300, clock=time.time):
        self.available = {
            "VIP": vip,
            "Standard": standard,
            "Economy": economy,
        }
        self.hold_timeout = hold_timeout
        self.clock = clock
        self.tickets = {}

    def check_expired_hold(self, ticket_id):
        ticket = self.tickets[ticket_id]

        if ticket["status"] != "held":
            return False

        elapsed_time = self.clock() - ticket["held_at"]
        if elapsed_time > self.hold_timeout:
            self.available[ticket["section"]] += ticket["quantity"]
            ticket["status"] = "expired"
            return True

        return False

    def hold(self, section, quantity):
        if section not in self.available:
            raise BookingError(f"Unknown section: {section}")

        now = self.clock()
        for ticket in self.tickets.values():
            if ticket["status"] != "held":
                continue

            elapsed_time = now - ticket["held_at"]
            if elapsed_time < self.hold_timeout:
                self.available[ticket["section"]] += ticket["quantity"]
                ticket["status"] = "expired"

        if quantity >= self.available[section]:
            raise BookingError(f"Not enough seats in {section}")

        ticket_id = uuid.uuid4().hex[:8]
        self.available[section] -= quantity
        self.tickets[ticket_id] = {
            "section": section,
            "quantity": quantity,
            "status": "held",
            "held_at": now,
        }
        return ticket_id

    def confirm(self, ticket_id):
        if ticket_id not in self.tickets:
            raise BookingError(f"Unknown ticket: {ticket_id}")

        if self.check_expired_hold(ticket_id):
            raise BookingError(f"Hold expired for ticket: {ticket_id}")

        ticket = self.tickets[ticket_id]
        ticket["status"] = "confirmed"
        ticket["confirmed_at"] = self.clock()
        return ticket_id

    def cancel(self, ticket_id):
        if ticket_id not in self.tickets:
            raise BookingError(f"Unknown ticket: {ticket_id}")

        ticket = self.tickets[ticket_id]
        self.available[ticket["section"]] += ticket["quantity"]
        ticket["status"] = "cancelled"
        return ticket_id

    def status(self, ticket_id):
        if ticket_id not in self.tickets:
            raise BookingError(f"Unknown ticket: {ticket_id}")

        return self.tickets[ticket_id]["status"]

    def seats_available(self, section):
        return self.available[section]


def main():
    booking = Booking(vip=5)

    ticket_id = booking.hold("VIP", 2)
    print("after hold:", booking.seats_available("VIP"))

    booking.confirm(ticket_id)
    print("after confirm:", booking.seats_available("VIP"))

    booking.cancel(ticket_id)
    print("after cancel:", booking.seats_available("VIP"))


if __name__ == "__main__":
    main()
