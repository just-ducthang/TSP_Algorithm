import csv
import math
import os
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np


RAW_CSV = os.path.join("data", "results_raw.csv")
OUT_DIR = "charts"


def load_raw(path):
    """Doc file CSV tho, chi giu cac dong status == 'ok'."""
    times = defaultdict(list)
    ops = defaultdict(list)
    gaps = defaultdict(list)

    with open(path, "r", encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            if row.get("status", "").strip() != "ok":
                continue
            n = int(row["n"])
            dtype = row["type"].strip()
            algo = row["algo"].strip()
            key = (algo, dtype, n)
            times[key].append(float(row["time_ms"]))
            ops[key].append(float(row["ops"]))
            gap_str = row.get("gap_pct", "").strip()
            if gap_str != "":
                gaps[key].append(float(gap_str))
    return times, ops, gaps


def series_stats(data, algo, dtype):
    """Tra ve (ns, means, stds) da sap xep tang dan theo n."""
    ns = sorted(k[2] for k in data.keys() if k[0] == algo and k[1] == dtype)
    if not ns:
        return np.array([]), np.array([]), np.array([])
    means = np.array([np.mean(data[(algo, dtype, n)]) for n in ns], dtype=float)
    stds = np.array([np.std(data[(algo, dtype, n)], ddof=1) if len(data[(algo, dtype, n)]) > 1 else 0.0 for n in ns], dtype=float)
    return np.array(ns, dtype=float), means, stds


def safe_log_yerr(means, stds):
    """Tranh thanh sai so duoi vuot xuong <= 0 khi ve tren truc log."""
    lower = np.minimum(stds, means * 0.85)
    return np.vstack([lower, stds])


def fit_const_log(ns, ys, func, min_n=0):
    """Uoc luong hang so c theo trung binh hinh hoc (can bang sai so tuong doi tren thang log)."""
    pts = [(n, y, func(n)) for n, y in zip(ns, ys) if n >= min_n and y > 0]
    if not pts:
        return None
    ratios = [math.log(y / fv) for _, y, fv in pts if fv > 0]
    if not ratios:
        return None
    return math.exp(sum(ratios) / len(ratios))


def fit_const_linear(ns, ys, func, min_n=0):
    """Uoc luong hang so c theo binh phuong toi thieu qua goc: y ~ c * f(n)."""
    pts = [(y, func(n)) for n, y in zip(ns, ys) if n >= min_n]
    if not pts:
        return None
    num = sum(y * fv for y, fv in pts)
    den = sum(fv * fv for _, fv in pts)
    return (num / den) if den > 0 else None


def save_fig(fig, name):
    os.makedirs(OUT_DIR, exist_ok=True)
    png_path = os.path.join(OUT_DIR, f"{name}.png")
    pdf_path = os.path.join(OUT_DIR, f"{name}.pdf")
    fig.tight_layout()
    fig.savefig(png_path, dpi=200)
    fig.savefig(pdf_path)
    plt.close(fig)
    print(f"[OK] Da xuat: {png_path} | {pdf_path}")


def f_fact(n):
    return float(math.factorial(int(n)))


def f_n2(n):
    return float(n) * float(n)


def plot_bruteforce(times, ops):
    fig, axes = plt.subplots(1, 2, figsize=(12, 4.8))
    fig.suptitle("Giải thuật Vét cạn (Brute Force) — Thực nghiệm và đường lý thuyết O(n!)", fontsize=12)

    configs = [
        (axes[0], times, "Thời gian thực thi (ms)", 6),
        (axes[1], ops, "Số phép toán cơ bản", 4),
    ]
    for ax, data, ylabel, min_fit_n in configs:
        ns, means, stds = series_stats(data, "BruteForce", "random")
        if len(ns) == 0:
            ax.set_title("Không có dữ liệu")
            continue
        ax.errorbar(ns, means, yerr=safe_log_yerr(means, stds), fmt="o-", capsize=3, label="Thực nghiệm (ngẫu nhiên ± SD)")
        c = fit_const_log(ns, means, f_fact, min_n=min_fit_n)
        if c is None:
            c = fit_const_log(ns, means, f_fact, min_n=0)
        if c is not None:
            theo = np.array([c * f_fact(n) for n in ns])
            ax.plot(ns, theo, "--", color="tab:red", label=f"Lý thuyết: {c:.2e} · n!")
        ax.set_yscale("log")
        ax.set_xlabel("Số thành phố (n)")
        ax.set_ylabel(ylabel)
        ax.set_xticks(ns)
        ax.grid(True, which="both", linestyle=":", alpha=0.6)
        ax.legend(fontsize=8)

    save_fig(fig, "bf_complexity")


def plot_bnb(times, ops):
    fig, axes = plt.subplots(1, 2, figsize=(12, 4.8))
    fig.suptitle("Giải thuật Nhánh cận (Branch and Bound) — Phân tích trường hợp & cận trên O(n!)", fontsize=12)

    style = {
        "best": ("s-", "tab:green", "Tốt nhất (best)"),
        "random": ("o-", "tab:blue", "Ngẫu nhiên (random ± SD)"),
        "worst": ("^-", "tab:orange", "Xấu nhất (worst)"),
    }
    configs = [
        (axes[0], times, "Thời gian thực thi (ms)"),
        (axes[1], ops, "Số phép toán cơ bản"),
    ]
    for ax, data, ylabel in configs:
        for dtype, (fmt, color, label) in style.items():
            ns, means, stds = series_stats(data, "BranchAndBound", dtype)
            if len(ns) == 0:
                continue
            if dtype == "random":
                ax.errorbar(ns, means, yerr=safe_log_yerr(means, stds), fmt=fmt, color=color, capsize=3, label=label)
            else:
                ax.plot(ns, means, fmt, color=color, label=label)

        # Uoc luong can tren O(n!) theo truong hop xau nhat (hoac random neu thieu worst)
        ns_w, m_w, _ = series_stats(data, "BranchAndBound", "worst")
        if len(ns_w) == 0:
            ns_w, m_w, _ = series_stats(data, "BranchAndBound", "random")
        if len(ns_w) > 0:
            ns_fit = ns_w[ns_w <= 12] if np.any(ns_w <= 12) else ns_w
            m_fit = m_w[:len(ns_fit)]
            c = fit_const_log(ns_fit, m_fit, f_fact, min_n=5)
            if c is None:
                c = fit_const_log(ns_fit, m_fit, f_fact, min_n=0)
            if c is not None:
                ns_ref = ns_fit
                theo = np.array([c * f_fact(n) for n in ns_ref])
                ax.plot(ns_ref, theo, "--", color="tab:red", label=f"Cận trên tham chiếu O(n!): {c:.2e} · n!")

        ax.set_yscale("log")
        ax.set_xlabel("Số thành phố (n)")
        ax.set_ylabel(ylabel)
        ax.grid(True, which="both", linestyle=":", alpha=0.6)
        ax.legend(fontsize=8)

    save_fig(fig, "bnb_complexity")


def plot_greedy(times, ops):
    fig, axes = plt.subplots(1, 2, figsize=(12, 4.8))
    fig.suptitle("Giải thuật Tham lam (Nearest Neighbor) — Thực nghiệm và đường lý thuyết O(n²)", fontsize=12)

    configs = [
        (axes[0], times, "Thời gian thực thi (ms)", 25),
        (axes[1], ops, "Số phép toán cơ bản", 0),
    ]
    for ax, data, ylabel, min_fit_n in configs:
        ns, means, stds = series_stats(data, "Greedy", "random")
        if len(ns) == 0:
            ax.set_title("Không có dữ liệu")
            continue
        ax.errorbar(ns, means, yerr=stds, fmt="o-", capsize=3, color="tab:purple", label="Thực nghiệm (ngẫu nhiên ± SD)")
        fit_min = min_fit_n if np.any(ns >= min_fit_n) else 0
        c = fit_const_linear(ns, means, f_n2, min_n=fit_min)
        if c is not None:
            ns_smooth = np.linspace(ns.min(), ns.max(), 200)
            theo = np.array([c * f_n2(n) for n in ns_smooth])
            ax.plot(ns_smooth, theo, "--", color="tab:red", label=f"Lý thuyết: {c:.2e} · n²")
        ax.set_xlabel("Số thành phố (n)")
        ax.set_ylabel(ylabel)
        ax.grid(True, linestyle=":", alpha=0.6)
        ax.legend(fontsize=8)

    save_fig(fig, "greedy_complexity")


def plot_compare_all(times, ops):
    fig, axes = plt.subplots(1, 2, figsize=(12.5, 5.0))
    fig.suptitle("So sánh cả 3 giải thuật trên dữ liệu ngẫu nhiên (thang log)", fontsize=12)

    algos = [
        ("BruteForce", "o-", "tab:red", "Vét cạn — O(n!)"),
        ("BranchAndBound", "s-", "tab:blue", "Nhánh cận (cắt tỉa)"),
        ("Greedy", "^-", "tab:green", "Tham lam — O(n²)"),
    ]
    configs = [
        (axes[0], times, "Thời gian thực thi (ms)"),
        (axes[1], ops, "Số phép toán cơ bản"),
    ]
    for ax, data, ylabel in configs:
        for algo, fmt, color, label in algos:
            ns, means, stds = series_stats(data, algo, "random")
            if len(ns) == 0:
                continue
            ax.errorbar(ns, means, yerr=safe_log_yerr(means, stds), fmt=fmt, color=color, capsize=3, label=label)
        ax.set_yscale("log")
        ax.set_xlabel("Số thành phố (n)")
        ax.set_ylabel(ylabel)
        ax.grid(True, which="both", linestyle=":", alpha=0.6)
        ax.legend(fontsize=8)

    save_fig(fig, "compare_all")


def plot_greedy_gap(gaps):
    fig, ax = plt.subplots(figsize=(7.5, 4.5))
    style = {
        "random": ("o-", "tab:blue", "Ngẫu nhiên (random)"),
        "best": ("s-", "tab:green", "Tốt nhất (best)"),
        "worst": ("^-", "tab:orange", "Xấu nhất (worst)"),
    }
    has_data = False
    for dtype, (fmt, color, label) in style.items():
        ns, means, stds = series_stats(gaps, "Greedy", dtype)
        if len(ns) == 0:
            continue
        has_data = True
        if dtype == "random":
            lower = np.minimum(stds, means)
            ax.errorbar(ns, means, yerr=np.vstack([lower, stds]), fmt=fmt, color=color, capsize=3, label="Ngẫu nhiên (± SD, đáy ≥ 0%)")
        else:
            ax.plot(ns, means, fmt, color=color, label=label)

    if not has_data:
        plt.close(fig)
        return

    ax.set_title("Tỉ lệ sai lệch (%) của Tham lam so với nghiệm tối ưu")
    ax.set_xlabel("Số thành phố (n)")
    ax.set_ylabel("Sai lệch (%)")
    ax.grid(True, linestyle=":", alpha=0.6)
    ax.legend(fontsize=8)
    save_fig(fig, "greedy_gap")


def main():
    if not os.path.exists(RAW_CSV):
        raise FileNotFoundError(f"Khong tim thay '{RAW_CSV}'. Hay chay bench.exe truoc.")
    times, ops, gaps = load_raw(RAW_CSV)
    plot_bruteforce(times, ops)
    plot_bnb(times, ops)
    plot_greedy(times, ops)
    plot_compare_all(times, ops)
    plot_greedy_gap(gaps)
    print("[OK] Hoan tat xuat toan bo do thi PNG & PDF tai thu muc 'charts/'.")


if __name__ == "__main__":
    main()