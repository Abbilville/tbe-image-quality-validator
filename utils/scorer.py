from config import CONFIG

def calculate_score(check_results: dict[str, bool]) -> int:
    """
    Hitung skor kualitas 0-100 dari hasil validasi per parameter.
    Skor awal 100, lalu dikurangi bobot setiap validator yang gagal.
    """
    weights = CONFIG.get("scoring", {}).get("weights", {})
    total_weight = sum(int(value) for value in weights.values())
    if total_weight <= 0:
        return 100

    deduction = 0

    for validator_name, is_valid in check_results.items():
        if not is_valid:
            deduction += int(weights.get(validator_name, 0))

    score = round(((total_weight - deduction) / total_weight) * 100)
    return max(0, min(100, int(score)))
