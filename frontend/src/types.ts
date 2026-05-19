export interface ProcessRow {
  pid: number;
  name: string;
  state: string;
  cpu_percent: number;
  rss_kb: number;
}

export interface MetricsPayload {
  load: [number, number, number];
  mem_total_kb: number;
  mem_used_kb: number;
  cpu_total_percent: number;
  processes: ProcessRow[];
}
