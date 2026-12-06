MARKERS = ["paying for:", "paying off:"]

def parse_payment(payment): 
    payment_id, amount, memo = payment.split(', ', maxsplit=2)
    invoice_id = ""
    
    for marker in MARKERS: 
        lower = memo.lower()
        if marker in lower: 
            _, invoice_id = lower.split(marker)
            invoice_id = invoice_id.strip() 
        
    return payment_id, int(amount), invoice_id

def parse_invoices(invoices): 
    invoices = [x.split(', ') for x in invoices]
    return invoices; 
    
class Solution: 
    def reconcilePayment(
        self, payment: str, invoices, forgiveness
    ) -> str:
        pay_id, amt, invoice_id = parse_payment(payment); 
        invoices = parse_invoices(invoices)

        tier_1 = [x for x in invoices if x[0] == invoice_id]
        tier_2 = [x for x in invoices if int(x[2]) == amt]
        tier_3 = [
            x for x in invoices
            if (amt - forgiveness) <= int(x[2]) <= (amt + forgiveness)
        ]

        for tier in [tier_1, tier_2, tier_3]: 
            tier.sort(key=lambda x : x[1])
            if tier: 
                iid, date, _ = tier[0]
                return f"Payment {pay_id} paid {amt} for invoice {iid} due on {date}"
            
        return f"Payment {pay_id} could not be matched to any invoice"

