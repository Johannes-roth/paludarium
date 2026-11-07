"""Checks Octopart exports against type_checks.csv: right part, package, price, quantity, stock.

Usage from the root folder: python3 hardware_design/procurement/octopart/check_exports.py hardware_design/procurement/octopart/export_*.csv
"""
import csv, re, sys, pathlib

HERE = pathlib.Path(__file__).parent
norm = lambda s: re.sub(r"[^A-Z0-9]", "", (s or "").upper())
rules = {norm(r["MPN"]): r for r in csv.DictReader(open(HERE / "type_checks.csv", encoding="utf-8"), delimiter=";") if r["MPN"]}

def check(row):
    r = rules.get(norm(row["Manufacturer Part Number"]))
    if r is None:
        return "?", "no check rule"
    if not row.get("Selected Distributor"):
        return "no offer", ""
    errors, warnings = [], []
    actual, expected = norm(row["Matched Part Number"]), norm(r["MPN"])
    desc = (row.get("Description") or "").upper()
    if r["Match"] == "exact":
        if not (actual == expected or actual.startswith(expected)):
            errors.append(f"other part: {row['Matched Part Number']} ({row['Matched Manufacturer']})")
        elif actual != expected:
            warnings.append(f"variant {row['Matched Part Number']}")
        if r["Manufacturer"] and norm(r["Manufacturer"])[:5] not in norm(row["Matched Manufacturer"]):
            errors.append(f"manufacturer {row['Matched Manufacturer']}")
    else:
        if expected not in actual:
            errors.append(f"other part: {row['Matched Part Number']}")
        if r["Must be in description"] and not any(k.upper() in desc for k in r["Must be in description"].split("|")):
            warnings.append(f"package not confirmed ({r['Must be in description']})")
    for k in filter(None, r["Must not be in description"].split("|")):
        if k.upper() in desc:
            errors.append(f"description contains {k}")
    price = float(row["Unit Price, €"])
    if not float(r["Price min"]) <= price <= float(r["Price max"]):
        errors.append(f"price €{price:.2f} implausible (€{r['Price min']}–€{r['Price max']})")
    if int(float(row["Total Quantity"])) > int(float(row["Quantity"])):
        warnings.append(f"minimum quantity {int(float(row['Total Quantity']))}")
    if int(float(row["Stock"])) < int(float(row["Quantity"])):
        errors.append(f"stock {row['Stock']} < need")
    if errors:
        return "WRONG", "; ".join(errors + warnings)
    return ("OK, check" if warnings else "OK"), "; ".join(warnings)

if __name__ == "__main__":
    for path in sys.argv[1:]:
        print(f"== {pathlib.Path(path).name}")
        reader = csv.DictReader(open(path, encoding="utf-8"))
        if "Matched Part Number" not in (reader.fieldnames or []):
            print("  skipped: column “Matched Part Number” missing (old export)")
            continue
        for row in reader:
            status, text = check(row)
            if status != "no offer":
                print(f"  {status:11} {row['Manufacturer Part Number']:24} {row.get('Selected Distributor_SKU', row.get('Selected Distributor SKU','')):30} {text}")
