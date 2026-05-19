/** Форматирование килобайт в человекочитаемый вид. */
export function formatKiB(kb: number): string {
  if (!Number.isFinite(kb) || kb <= 0) {
    return "0 KiB";
  }
  const units = ["KiB", "MiB", "GiB", "TiB"] as const;
  let value = kb;
  let i = 0;
  while (value >= 1024 && i < units.length - 1) {
    value /= 1024;
    i += 1;
  }
  const digits = i === 0 ? 0 : i === 1 ? 2 : 1;
  return `${value.toFixed(digits)} ${units[i]}`;
}

export function formatPercent(v: number): string {
  return Number.isFinite(v) ? v.toFixed(1) : "0.0";
}

export function formatLoad(v: number): string {
  return Number.isFinite(v) ? v.toFixed(2) : "—";
}
