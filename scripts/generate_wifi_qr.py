#!/usr/bin/env python3
"""Projedeki include/config.h dosyasindan Wi-Fi AP bilgilerini okuyup QR kod uretir.

Kullanim:
  python3 scripts/generate_wifi_qr.py
  python3 scripts/generate_wifi_qr.py --out wifi_qr.png
  python3 scripts/generate_wifi_qr.py --svg --out wifi_qr.svg
  python3 scripts/generate_wifi_qr.py --poi d-001 --floor 0
  python3 scripts/generate_wifi_qr.py --no-file   # sadece terminale yazdir
"""

from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path


ROOT_DIR = Path(__file__).resolve().parent.parent
DEFAULT_CONFIG = ROOT_DIR / "include" / "config.h"
DEFAULT_OUT_PNG = ROOT_DIR / "wifi_qr.png"


def parse_config_wifi(config_path: Path) -> tuple[str, str]:
    """include/config.h icinden AP_SSID ve AP_PASSWORD degerlerini okur."""
    if not config_path.is_file():
        raise FileNotFoundError(f"Konfigurasyon dosyasi bulunamadi: {config_path}")

    text = config_path.read_text(encoding="utf-8")

    def extract_define(name: str) -> str | None:
        pattern = rf'^\s*#define\s+{re.escape(name)}\s+"((?:\\.|[^"\\])*)"'
        match = re.search(pattern, text, flags=re.MULTILINE)
        if not match:
            return None
        return bytes(match.group(1), "utf-8").decode("unicode_escape")

    ssid = extract_define("AP_SSID")
    password = extract_define("AP_PASSWORD") or ""

    if not ssid:
        raise ValueError(f"{config_path} icinde AP_SSID tanimi bulunamadi.")
    return ssid, password


def escape_wifi_field(value: str) -> str:
    """ZXing Wi-Fi QR standardina gore ozel karakterleri kacar."""
    for ch in ("\\", ";", ",", ":"):
        value = value.replace(ch, f"\\{ch}")
    return value


def build_wifi_payload(
    ssid: str,
    password: str,
    *,
    hidden: bool = False,
    poi: str | None = None,
    floor: int | None = None,
    zone: str | None = None,
) -> str:
    auth = "WPA" if password else "nopass"
    hidden_str = ";H:true" if hidden else ""
    payload = (
        f"WIFI:T:{auth};S:{escape_wifi_field(ssid)};"
        f"P:{escape_wifi_field(password)}{hidden_str};;"
    )

    if poi:
        parts: list[str] = []
        if floor is not None:
            parts.append(f"FLOOR:{floor};")
        parts.append(f"POI:{poi};")
        if zone:
            parts.append(f"ZONE:{zone};")
        payload += "".join(parts) + ";"

    return payload


def generate_with_qrencode(
    payload: str,
    out_path: Path | None,
    *,
    svg: bool,
    show_terminal: bool,
) -> None:
    if show_terminal:
        subprocess.run(["qrencode", "-t", "UTF8", payload], check=True)

    if out_path is not None:
        out_path.parent.mkdir(parents=True, exist_ok=True)
        cmd = ["qrencode", "-m", "2", "-o", str(out_path)]
        if svg:
            cmd.extend(["-t", "SVG"])
        else:
            cmd.extend(["-s", "10", "-l", "M"])
        cmd.append(payload)
        subprocess.run(cmd, check=True)


def generate_with_python_qrcode(
    payload: str,
    out_path: Path | None,
    *,
    show_terminal: bool,
) -> None:
    import qrcode  # type: ignore[import-not-found]

    qr = qrcode.QRCode(border=2, box_size=10)
    qr.add_data(payload)
    qr.make(fit=True)

    if show_terminal:
        qr.print_ascii(invert=True)

    if out_path is not None:
        out_path.parent.mkdir(parents=True, exist_ok=True)
        img = qr.make_image(fill_color="black", back_color="white")
        img.save(out_path)


def main() -> int:
    parser = argparse.ArgumentParser(
        description="include/config.h Wi-Fi bilgilerinden QR kod olusturur."
    )
    parser.add_argument(
        "--config",
        type=Path,
        default=DEFAULT_CONFIG,
        help="config.h dosya yolu (varsayilan: include/config.h)",
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=DEFAULT_OUT_PNG,
        help="Cikti dosyasi (varsayilan: wifi_qr.png)",
    )
    parser.add_argument(
        "--svg",
        action="store_true",
        help="PNG yerine SVG vektor dosyasi uret (qrencode gerektirir)",
    )
    parser.add_argument(
        "--no-file",
        action="store_true",
        help="Dosya kaydetme, sadece terminale yazdir",
    )
    parser.add_argument(
        "--no-terminal",
        action="store_true",
        help="Terminale QR yazdirma, sadece dosyaya kaydet",
    )
    parser.add_argument("--hidden", action="store_true", help="Gizli SSID (H:true)")
    parser.add_argument("--poi", help="Opsiyonel hibrit QR icin POI ID (orn: d-001)")
    parser.add_argument("--floor", type=int, help="Opsiyonel hibrit QR icin kat no")
    parser.add_argument("--zone", help="Opsiyonel hibrit QR icin zone ID")
    args = parser.parse_args()

    ssid, password = parse_config_wifi(args.config)
    payload = build_wifi_payload(
        ssid,
        password,
        hidden=args.hidden,
        poi=args.poi,
        floor=args.floor,
        zone=args.zone,
    )

    out_path: Path | None = None
    if not args.no_file:
        out_path = args.out
        if args.svg and out_path == DEFAULT_OUT_PNG:
            out_path = ROOT_DIR / "wifi_qr.svg"

    print(f"SSID    : {ssid}")
    print(f"Sifre   : {password if password else '(yok / acik ag)'}")
    print(f"Payload : {payload}")
    print()

    if shutil.which("qrencode"):
        generate_with_qrencode(
            payload,
            out_path,
            svg=args.svg,
            show_terminal=not args.no_terminal,
        )
    else:
        if args.svg:
            print("Hata: SVG cikti icin 'qrencode' kurulu olmali.", file=sys.stderr)
            return 1
        try:
            generate_with_python_qrcode(
                payload,
                out_path,
                show_terminal=not args.no_terminal,
            )
        except ImportError:
            print(
                "Hata: 'qrencode' veya Python 'qrcode' paketi bulunamadi.\n"
                "Kurulum: sudo pacman -S qrencode   veya   pip install qrcode[pil]",
                file=sys.stderr,
            )
            return 1

    if out_path is not None:
        print(f"QR kod kaydedildi: {out_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
