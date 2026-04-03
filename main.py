import argparse
from validator import validate_image

def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Image Quality Validator for drone imagery (single image mode)."
    )
    parser.add_argument("image_path", help="Path ke file gambar yang akan divalidasi")
    return parser

def main() -> int:
    parser = build_parser()
    args = parser.parse_args()

    result = validate_image(args.image_path)
    print(result.to_json())
    return 0 if result.status == "VALID" else 1

if __name__ == "__main__":
    raise SystemExit(main())
