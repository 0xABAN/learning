import csv 

FIELDS = [
    "product_description",
	"full_statement_descriptor",
	"short_statement_descriptor",
	"business_name",
	"business_profile_name",
	"url"
]

BLOCK_LIST = {
    "ONLINE STORE",
    "ECOMMERCE", 
    "RETAIL", 
    "SHOP", 
    "GENERAL MERCHANDISE"
}

def get_output(name, valid): 
    if valid: 
        return "VERIFIED:" + 6 * " " + name

    return "NOT VERIFIED:" + 2 * " " + name

def get_words(field): 
    chars = [ch for ch in field.lower() if ch.isalpha() or ch == " "]
    return {word for word in "".join(chars).split() if word not in {"llc", "inc"}}

def solve(csv_data): 
    data = list(csv.DictReader(csv_data.splitlines()))
    output = []

    for row in data: 
        cleaned = {field: (row[field] or "").strip() for field in FIELDS} 
        name = cleaned["business_name"]
        
        if not name: 
            continue 
        
        if not all(cleaned.values()): 
            output.append(get_output(name, valid=False))
            continue

        if not 5 <= len(cleaned["full_statement_descriptor"]) <= 31: 
            output.append(get_output(name, valid=False))
            continue
    
        if any(ban in cleaned["full_statement_descriptor"].upper() for ban in BLOCK_LIST): 
            output.append(get_output(name, valid=False))
            continue
        
        full_desc = get_words(cleaned[FIELDS[1]])
        business_name = get_words(cleaned[FIELDS[3]])
        profile = get_words(cleaned[FIELDS[4]])
    
        n = len(full_desc) 
        shares_half = (n <= 2 * len(full_desc & business_name) or \
                       n <= 2 * len(full_desc & profile))

        if not shares_half: 
            output.append(get_output(name, valid=False))
            continue 

        #valid path 
        output.append(get_output(name, valid=True))

    return output
        
        
         
