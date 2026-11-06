"""Checks Octopart exports against type_checks.csv: right part, package, price, quantity, stock.

Usage from the root folder: python3 hardware_design/procurement/octopart/check_exports.py hardware_design/procurement/octopart/export_*.csv
"""
import csv, re, sys, pathlib

HERE = pathlib.Path(__file__).parent
norm = lambda s: re.sub(r"[^A-Z0-9]", "", (s or "").upper())
regeln = {norm(r["MPN"]): r for r in csv.DictReader(open(HERE / "type_checks.csv", encoding="utf-8"), delimiter=";") if r["MPN"]}

def pruefe(z):
    r = regeln.get(norm(z["Hersteller-Teilenummer"]))
    if r is None:
        return "?", "no check rule"
    if not z.get("Selected Distributor"):
        return "no offer", ""
    fehler, hinweise = [], []
    ist, soll = norm(z["Matched Part Number"]), norm(r["MPN"])
    desc = (z.get("Description") or "").upper()
    if r["Abgleich"] == "exakt":
        if not (ist == soll or ist.startswith(soll)):
            fehler.append(f"other part: {z['Matched Part Number']} ({z['Matched Manufacturer']})")
        elif ist != soll:
            hinweise.append(f"variant {z['Matched Part Number']}")
        if r["Hersteller"] and norm(r["Hersteller"])[:5] not in norm(z["Matched Manufacturer"]):
            fehler.append(f"manufacturer {z['Matched Manufacturer']}")
    else:
        if soll not in ist:
            fehler.append(f"other part: {z['Matched Part Number']}")
        if r["Muss in Beschreibung"] and not any(k.upper() in desc for k in r["Muss in Beschreibung"].split("|")):
            hinweise.append(f"package not confirmed ({r['Muss in Beschreibung']})")
    for k in filter(None, r["Darf nicht in Beschreibung"].split("|")):
        if k.upper() in desc:
            fehler.append(f"description contains {k}")
    preis = float(z["Unit Price, €"])
    if not float(r["Preis min"]) <= preis <= float(r["Preis max"]):
        fehler.append(f"price €{preis:.2f} implausible (€{r['Preis min']}–€{r['Preis max']})")
    if int(float(z["Total Quantity"])) > int(float(z["Menge"])):
        hinweise.append(f"minimum quantity {int(float(z['Total Quantity']))}")
    if int(float(z["Stock"])) < int(float(z["Menge"])):
        fehler.append(f"stock {z['Stock']} < need")
    if fehler:
        return "WRONG", "; ".join(fehler + hinweise)
    return ("OK, check" if hinweise else "OK"), "; ".join(hinweise)

if __name__ == "__main__":
    for datei in sys.argv[1:]:
        print(f"== {pathlib.Path(datei).name}")
        leser = csv.DictReader(open(datei, encoding="utf-8"))
        if "Matched Part Number" not in (leser.fieldnames or []):
            print("  skipped: column “Matched Part Number” missing (old export)")
            continue
        for z in leser:
            status, text = pruefe(z)
            if status != "no offer":
                print(f"  {status:11} {z['Hersteller-Teilenummer']:24} {z.get('Selected Distributor_SKU', z.get('Selected Distributor SKU','')):30} {text}")
