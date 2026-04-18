#!/usr/bin/env python3
import json
import re
import statistics
import sys
from pathlib import Path


RUN_RE = re.compile(
    r"Run (?P<run>\d+): keygen=(?P<keygen>\d+) us "
    r"sign=(?P<sign>\d+) us verify=(?P<verify>\d+) us "
    r"verify_ok=(?P<verify_ok>\d+) pk=(?P<pk>[0-9a-f.]+)"
)
AVG_RE = re.compile(r"Average (?P<name>keygen|sign|verify):\s+(?P<value>\d+) us")


def build_stats(runs: list[dict]) -> dict:
    stats = {}

    for metric in ("keygen_us", "sign_us", "verify_us"):
        values = [run[metric] for run in runs]
        stats[metric] = {
            "min_us": min(values),
            "max_us": max(values),
            "stdev_us": round(statistics.pstdev(values), 2),
        }

    return stats


def parse_log(text: str, log_path: Path) -> dict:
    runs = []
    averages = {}

    for line in text.splitlines():
        match = RUN_RE.search(line)
        if match:
            runs.append(
                {
                    "run": int(match.group("run")),
                    "keygen_us": int(match.group("keygen")),
                    "sign_us": int(match.group("sign")),
                    "verify_us": int(match.group("verify")),
                    "verify_ok": bool(int(match.group("verify_ok"))),
                    "pk_prefix": match.group("pk"),
                }
            )
            continue

        match = AVG_RE.search(line)
        if match:
            averages[f"{match.group('name')}_us"] = int(match.group("value"))

    if not runs:
        raise ValueError("No se encontraron ejecuciones ML-DSA en el log")

    if len(averages) != 3:
        raise ValueError("No se encontraron las medias completas en el log")

    return {
        "runs": runs,
        "averages": averages,
        "stats": build_stats(runs),
        "all_verify_ok": all(run["verify_ok"] for run in runs),
        "num_runs": len(runs),
        "log_path": str(log_path),
    }


def to_markdown(data: dict) -> str:
    lines = [
        "# Resultado automatizado ML-DSA sobre OP-TEE/QEMU",
        "",
        f"- Log analizado: `{data['log_path']}`",
        f"- Numero de ejecuciones: {data['num_runs']}",
        f"- Verificacion correcta en todas las ejecuciones: "
        f"{'si' if data['all_verify_ok'] else 'no'}",
        "",
        "| Run | Keygen (us) | Sign (us) | Verify (us) | verify_ok | pk prefix |",
        "| --- | ---: | ---: | ---: | --- | --- |",
    ]

    for run in data["runs"]:
        lines.append(
            f"| {run['run']} | {run['keygen_us']} | {run['sign_us']} | "
            f"{run['verify_us']} | {int(run['verify_ok'])} | {run['pk_prefix']} |"
        )

    lines.extend(
        [
            "",
            "## Medias",
            "",
            f"- Keygen: {data['averages']['keygen_us']} us",
            f"- Sign: {data['averages']['sign_us']} us",
            f"- Verify: {data['averages']['verify_us']} us",
            "",
            "## Resumen estadístico",
            "",
            f"- Keygen: min {data['stats']['keygen_us']['min_us']} us, "
            f"max {data['stats']['keygen_us']['max_us']} us, "
            f"desviacion tipica {data['stats']['keygen_us']['stdev_us']} us",
            f"- Sign: min {data['stats']['sign_us']['min_us']} us, "
            f"max {data['stats']['sign_us']['max_us']} us, "
            f"desviacion tipica {data['stats']['sign_us']['stdev_us']} us",
            f"- Verify: min {data['stats']['verify_us']['min_us']} us, "
            f"max {data['stats']['verify_us']['max_us']} us, "
            f"desviacion tipica {data['stats']['verify_us']['stdev_us']} us",
            "",
        ]
    )

    return "\n".join(lines)


def main() -> int:
    if len(sys.argv) not in (2, 4):
        print(
            "Uso: parse_ml_dsa_qemu_log.py <serial0.log> "
            "[--markdown <salida.md>]",
            file=sys.stderr,
        )
        return 2

    log_path = Path(sys.argv[1])
    data = parse_log(log_path.read_text(encoding="utf-8", errors="replace"), log_path)
    print(json.dumps(data, indent=2, sort_keys=True))

    if len(sys.argv) == 4:
        if sys.argv[2] != "--markdown":
            print("Parametro no soportado", file=sys.stderr)
            return 2
        md_path = Path(sys.argv[3])
        md_path.write_text(to_markdown(data), encoding="utf-8")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
