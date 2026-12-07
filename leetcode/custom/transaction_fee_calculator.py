STANDARD = {
    "card": (0.029, 30), "klarna": (0.035, 50), "bank_transfer": (0.008, 0)
}
IRELAND = {
    "card": (0.019, 20), "klarna": (0.025, 40), "bank_transfer": (0.008, 0)
}

def read_csv(csvData): 
    data = csvData.splitlines()
    header = data[0].split(',')

    return [
        dict(zip(header, line.split(',')))
        for line in data[1:]
    ]

def get_fee(row): 
    if row["status"] != "payment_completed": 
        return "0"
    
    amount = int(row["amount"])
    provider = row["payment_provider"] 
    rates = IRELAND if row["buyer_country"] == "ie" else STANDARD
    percent, fixed = rates[provider]
    fee = amount * percent + fixed
    
    return int(fee) # lose the fractional component

class Solution:
    def calculateFees(self, csvData: str):
        """
        need: 

        id, trans_type, payment_provider, fee
        """ 

        data = read_csv(csvData)
        output = ["id,transaction_type,payment_provider,fee"]
        
        for r in data: 
            fee = get_fee(r)
            output.append(f"{r["id"]},{r["transaction_type"]},{r["payment_provider"],{fee}}")

        return output


with open("input.csv", 'r', encoding='utf-8') as f:
    text = f.read()
            
soln = Solution()
print(soln.calculateFees(text))
            
             
