import csv 
from collections import defaultdict

STANDARD_RATES = {
    "card": {"rate": 0.029, "adds": 30},
    "klarna": {"rate": 0.035, "adds": 50},
    "bank_transfer": {"rate": 0.008, "adds": 0}
}

IRELAND_RATES = {
    "card": {"rate": 0.019, "adds": 20},
    "klarna": {"rate": 0.025, "adds": 40},
    "bank_transfer": {"rate": 0.008, "adds": 0}
}

FEE_WAIVER_THRESHOLD = 10_000

OUTPUT_HEADER = ["id", "transaction_type", "payment_provider", "fee"]

def apply_fee(row, running_sum): 
    if row["status"] != "payment_completed": 
        return 0 
    
    merchant = row["merchant_id"]
    provider = row["payment_provider"]
    
    if running_sum[(merchant, provider)] > FEE_WAIVER_THRESHOLD: 
        return 0 
        
    amount = int(row["amount"]) 
    running_sum[(merchant, provider)] += amount
    
    rates = STANDARD_RATES if row["buyer_country"] != "ie" else IRELAND_RATES
    percent = rates[provider]["rate"]
    fixed = rates[provider]["adds"]
    fee = int(amount * percent + fixed)
    
    return fee;  
     
    
def solve(csv_data): 
    """
    REMEMBER: round fee down

    for reference: 

    id,reference,amount,currency,date,merchant_id,buyer_country,transaction_type,payment_provider,status

    part 3: 

    check total of (completed) transactions 

    iff that total > 10_000, then: 
        fee = 0 

    {
        (merchant, payment_provider): running_sum
    } 
    """
    
    data = list(csv.DictReader(csv_data.splitlines()))
    output = [",".join(OUTPUT_HEADER)]
    
    running_sum = defaultdict(int)
    
    for row in data: 
        fee = apply_fee(row, running_sum)
        
        output.append(
            f"{row["id"]},{row["transaction_type"]},{row["payment_provider"]},{fee}"
        ) 

    return output
    
    

    
def main(): 
    pass 

if __name__ == "__main__": 
    main()
