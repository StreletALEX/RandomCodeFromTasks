import math

# =========================
# DATE DE TEST
# =========================
puncte_interes = [
    {"id": 1, "nume": "Pizza Hut", "tip": "restaurant", "x": 100, "y": 150},
    {"id": 2, "nume": "Farmacie Sensiblu", "tip": "farmacie", "x": 250, "y": 300},
    {"id": 3, "nume": "ATM BCR", "tip": "ATM", "x": 180, "y": 220},
    {"id": 4, "nume": "Petrom", "tip": "benzinarie", "x": 320, "y": 180},
    {"id": 5, "nume": "KFC", "tip": "restaurant", "x": 150, "y": 200},
    {"id": 6, "nume": "McDonald's", "tip": "restaurant", "x": 280, "y": 260},
    {"id": 7, "nume": "Farmacie Catena", "tip": "farmacie", "x": 200, "y": 180},
    {"id": 8, "nume": "ATM ING", "tip": "ATM", "x": 120, "y": 290},
    {"id": 9, "nume": "OMV", "tip": "benzinarie", "x": 350, "y": 100},
    {"id": 10, "nume": "Subway", "tip": "restaurant", "x": 190, "y": 310},
]

# =========================
# FUNCȚII
# =========================
def calculeaza_distanta(p1, p2):
    return math.sqrt((p2["x"] - p1["x"])**2 + (p2["y"] - p1["y"])**2)

def filtreaza_dupa_tip(puncte, tip):
    return [p for p in puncte if p["tip"].lower() == tip.lower()]

def gaseste_cele_mai_apropiate(puncte, pozitie_user, tip, top_n):
    puncte_filtrate = filtreaza_dupa_tip(puncte, tip)

    if not puncte_filtrate:
        return []

    rezultate = []
    for p in puncte_filtrate:
        copie = p.copy()
        copie["distanta"] = calculeaza_distanta(pozitie_user, p)
        rezultate.append(copie)

    rezultate.sort(key=lambda p: p["distanta"])
    return rezultate[:top_n]

def afiseaza_harta_ASCII(puncte, pozitie_user, latime=40, inaltime=20):
    harta = [[" " for _ in range(latime)] for _ in range(inaltime)]

    simboluri = {
        "restaurant": "R",
        "farmacie": "F",
        "ATM": "A",
        "benzinarie": "B"
    }

    def scale(coord, max_coord, dim):
        return int(coord / max_coord * (dim - 1))

    ux = scale(pozitie_user["x"], 400, latime)
    uy = scale(pozitie_user["y"], 400, inaltime)
    harta[uy][ux] = "U"

    for p in puncte:
        x = scale(p["x"], 400, latime)
        y = scale(p["y"], 400, inaltime)
        if harta[y][x] == " ":
            harta[y][x] = simboluri.get(p["tip"], "?")

    print("\n" + "=" * (latime + 2))
    for r in harta:
        print("|" + "".join(r) + "|")
    print("=" * (latime + 2))
    print("U=Tu R=Restaurant F=Farmacie A=ATM B=Benzinarie\n")

# =========================
# MAIN
# =========================
def main():
    print("=== LOCALIZARE PUNCTE DE INTERES ===\n")

    x = int(input("X utilizator (0-400): "))
    y = int(input("Y utilizator (0-400): "))
    pozitie_user = {"x": x, "y": y}

    tipuri = sorted(set(p["tip"] for p in puncte_interes))
    print("\nTipuri disponibile:", ", ".join(tipuri))

    tip = input("Tip cautat: ")
    n = int(input("Numar rezultate: "))

    rezultate = gaseste_cele_mai_apropiate(
        puncte_interes,
        pozitie_user,
        tip,
        n
    )

    if not rezultate:
        print("\nNu s-au gasit rezultate.")
        return

    print(f"\nCele mai apropiate {tip}(e):\n")
    for i, p in enumerate(rezultate, 1):
        print(f"{i}. {p['nume']}")
        print(f"   Distanta: {p['distanta']:.2f} m")
        print(f"   Coordonate: ({p['x']}, {p['y']})\n")

    v = input("Afisezi harta? (da/nu): ")
    if v.lower() == "da":
        afiseaza_harta_ASCII(rezultate, pozitie_user)

# =========================
# RUN
# =========================
if __name__ == "__main__":
    main()
