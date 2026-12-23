MARKERS = ["paying for:", "paying off:"]

def print_answer(is_valid, p_id, amount="", i_id="", date=""): 
    if is_valid: 
        return f"Payment {p_id} paid {amount} for invoice {i_id} due on {date}"
    
    return f"Payment {p_id} could not be matched to any invoice"
    
def solve(payment, invoices, forgiveness): 
    """
    find the invoice this payment settles 

    payment = "payment-id, amount, memo"
    invoices = "invoice-id, due-date, amount"
        due-date = "YYYY-MM-DD"
    amount = int 
    forgiveness >= 0 & represents threshold by which we can be "off" in a payment
    """
    
    p_id, amount, memo = payment.split(", ", maxsplit=3)
    
    memo_id = ""
    for marker in MARKERS: 
        frag = memo.split(marker)
        memo_id = memo_id if len(frag) != 2 else frag[1].lower()
    
    tier_1, tier_2, tier_3, = [], [], [] 
    
    for i_id, date, total in invoices.split(", "): 
        data = (date, i_id)
        
        if i_id.lower() == memo_id: 
            tier_1.append(data)
            continue

        elif amount == total: 
            tier_2.append(data)

        elif int(amount) - forgiveness <= int(total) <= int(amount) + forgiveness:
            tier_3.append(data)

    if tier_1: 
        date, i_id = min(tier_1)
        print_answer(True, p_id, amount, i_id, date)

    elif tier_2: 
        date, i_id = min(tier_2)
        print_answer(True, p_id, amount, i_id, date)
        
    elif tier_3: 
        date, i_id =  min(tier_3)
        print_answer(True, p_id, amount, i_id, date)
        
    else: 

        print_answer(True, p_id)

        

        
            
         
         
    
    
