import type { MetricsPayload } from "./types.js";

const METRICS_URL = "/api/metrics";

export async function fetchMetrics(signal?: AbortSignal): Promise<MetricsPayload> {
  const res = await fetch(METRICS_URL, { cache: "no-store", signal });
  if (!res.ok) {
    throw new Error(`HTTP ${res.status}`);
  }
  return (await res.json()) as MetricsPayload;
}
