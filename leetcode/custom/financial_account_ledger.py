# cutoff, settle_day 
FUNDS_FACTORY = {
    "WIRE": (17, 0, True), 
    "ACH": (20, 1, True), 
    "STABLECOIN": (24, 0, False)
}

def process_funds(acc_to_any, acc_to_latest, acc_id, method, amount, time): 
    cutoff, settle_day, skip_weekends = FUNDS_FACTORY[method] 
    day, hour = process_time(time) 
    
    if skip_weekends: 
        day = 0
        hour = 0
        
    if hour > cutoff: 
        day = (day + 1) % 7
        hour = 0
    
    day = (day + settle_day) % 7

    acc_to_any[acc_id][(day, hour)] = amount
    acc_to_latest[acc_id].append((day, hour, amount))

    
    
def process_time(time): 
    time = time.split(',')  
    
    day = int(time[0])
    hour = 0 if len(time) != 2 else int(time[1])

    return day, hour

class Solution: 
    def processLedger(self, commands): 
        """
        need to query for acc_id + latest time, fast 
        need to query for acc_id + any time, fast 

        any time: 

        acc_id: {
            (day, hour): balance
        }

        acc_id: {
            [(day, hour, balance)]
        }
        """
        
        acc_to_any = {}
        acc_to_latest = {} 
        output = []
        
        for cmd, *params in commands: 
            if cmd == "INIT": 
                acc_id, balance = params 
                day, hour = 0, 0 

                if acc_id not in acc_to_any: 
                    acc_to_any[acc_id][(day, hour)] = balance
                    acc_to_latest[acc_id].append((day, hour, balance))
                    
            elif cmd == "FUND":
                time, acc_id, method, amount = params
                process_funds(acc_to_any, acc_to_latest, acc_id, method, amount, time)
                
            elif cmd == "BALANCE": 
                time, acc_id = params
                day, hour = process_time(time)

                amount = 0 
                for d, h, balance in acc_to_latest[acc_id]: 
                    if (d, h) > (day, hour): 
                        continue
                    amount += balance
                output.append(amount)
                


                
