#!/usr/bin/env python3
import json
import re
import statistics
import sys
from pathlib import Path


RUN_RE = re.compile(
    r"Run (?P<run>\d+): keygen=(?P<keygen>\d+) us "
    r"encaps=(?P<encaps>\d+) us decaps=(?P<decaps>\d+) us "
    r"shared_secret_ok=(?P<shared_secret_ok>\d+) ct=(?P<ct>[0-9a-f.]+)"
)
AVG_RE = re.compile(r"Average (?P<name>keygen|encaps|decaps):\s+(?P<value>\d+) us")


def build_stats(runs: list[dict]) -> dict:
    stats = {}

    for metric in ("keygen_us", "encaps_us", "decaps_us"):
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
                    "encaps_us": int(match.group("encaps")),
                    "decaps_us": int(match.group("decaps")),
                    "shared_secret_ok": bool(int(match.group("shared_secret_ok"))),
                    "ct_prefix": match.group("ct"),
                }
            )
            continue

        match = AVG_RE.search(line)
        if match:
            averages[f"{match.group('name')}_us"] = int(match.group("value"))

    if not runs:
        raise ValueError("No se encontraron ejecuciones ML-KEM en el log")

    if len(averages) != 3:
        raise ValueError("No se encontraron las medias completas en el log")

    return {
        "runs": runs,
        "averages": averages,
        "stats": build_stats(runs),
        "all_shared_secret_ok": all(run["shared_secret_ok"] for run in runs),
        "num_runs": len(runs),
        "log_path": str(log_path),
    }


def to_markdown(data: dict) -> str:
    lines = [
        "# Resultado automatizado ML-KEM sobre OP-TEE/QEMU",
        "",
        f"- Log analizado: `{data['log_path']}`",
        f"- Numero de ejecuciones: {data['num_runs']}",
        f"- Secreto compartido correcto en todas las ejecuciones: "
        f"{'si' if data['all_shared_secret_ok'] else 'no'}",
        "",
        "| Run | Keygen (us) | Encaps (us) | Decaps (us) | shared_secret_ok | ct prefix |",
        "| --- | ---: | ---: | ---: | --- | --- |",
    ]

    for run in data["runs"]:
        lines.append(
            f"| {run['run']} | {run['keygen_us']} | {run['encaps_us']} | "
            f"{run['decaps_us']} | {int(run['shared_secret_ok'])} | {run['ct_prefix']} |"
        )

    lines.extend(
        [
            "",
            "## Medias",
            "",
            f"- Keygen: {data['averages']['keygen_us']} us",
            f"- Encaps: {data['averages']['encaps_us']} us",
            f"- Decaps: {data['averages']['decaps_us']} us",
            "",
            "## Resumen estadístico",
            "",
            f"- Keygen: min {data['stats']['keygen_us']['min_us']} us, "
            f"max {data['stats']['keygen_us']['max_us']} us, "
            f"desviacion tipica {data['stats']['keygen_us']['stdev_us']} us",
            f"- Encaps: min {data['stats']['encaps_us']['min_us']} us, "
            f"max {data['stats']['encaps_us']['max_us']} us, "
            f"desviacion tipica {data['stats']['encaps_us']['stdev_us']} us",
            f"- Decaps: min {data['stats']['decaps_us']['min_us']} us, "
            f"max {data['stats']['decaps_us']['max_us']} us, "
            f"desviacion tipica {data['stats']['decaps_us']['stdev_us']} us",
            "",
        ]
    )

    return "\n".join(lines)


def main() -> int:
    if len(sys.argv) not in (2, 4):
        print(
            "Uso: parse_ml_kem_qemu_log.py <serial0.log> "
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
