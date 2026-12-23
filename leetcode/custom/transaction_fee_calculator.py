"""
timestamp_seconds,unique_id,amount,card_number,merchant
"""

import csv 

def parse_data(csv_string): 
    """
    list(dict)

    timestamp: 5, unique id, etc ...
    """
    return list(csv.DictReader(csv_string.splitlines()))
    

def solve(csv_string): 
    requests_df = parse_data(csv_string) 

    
    
     
    return " ".join(output)
