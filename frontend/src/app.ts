import { fetchMetrics } from "./api.js";
import { formatKiB, formatLoad, formatPercent } from "./format.js";
import "./motion-bar.js";
import type { MotionBar } from "./motion-bar.js";
import type { MetricsPayload } from "./types.js";

const POLL_MS = 1000;

const els = {
  status: document.getElementById("status")!,
  cpuBar: document.getElementById("cpu-bar") as MotionBar,
  memBar: document.getElementById("mem-bar") as MotionBar,
  cpuValue: document.getElementById("cpu-value")!,
  load1: document.getElementById("load-1")!,
  load5: document.getElementById("load-5")!,
  load15: document.getElementById("load-15")!,
  memUsed: document.getElementById("mem-used")!,
  memTotal: document.getElementById("mem-total")!,
  procBody: document.getElementById("proc-body")!,
};

function setStatus(text: string, ok: boolean): void {
  els.status.textContent = text;
  els.status.className = ok ? "ok" : "err";
}

function render(data: MetricsPayload): void {
  const cpu = Math.max(0, Math.min(100, data.cpu_total_percent));
  els.cpuBar.value = cpu;
  els.cpuValue.textContent = formatPercent(cpu);

  const [l1, l5, l15] = data.load;
  els.load1.textContent = formatLoad(l1);
  els.load5.textContent = formatLoad(l5);
  els.load15.textContent = formatLoad(l15);

  const memPct =
    data.mem_total_kb > 0 ? (100 * data.mem_used_kb) / data.mem_total_kb : 0;
  els.memBar.value = memPct;
  els.memUsed.textContent = formatKiB(data.mem_used_kb);
  els.memTotal.textContent = formatKiB(data.mem_total_kb);

  const rows = data.processes
    .map(
      (p) => `<tr>
        <td>${p.pid}</td>
        <td title="${escapeHtml(p.name)}">${escapeHtml(p.name)}</td>
        <td>${escapeHtml(p.state)}</td>
        <td class="num">${formatPercent(p.cpu_percent)}</td>
        <td class="num">${formatKiB(p.rss_kb)}</td>
      </tr>`,
    )
    .join("");
  els.procBody.innerHTML = rows || `<tr><td colspan="5" class="muted">нет данных (подождите 1–2 с)</td></tr>`;
}

function escapeHtml(s: string): string {
  return s
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}

async function tick(controller: AbortController): Promise<void> {
  try {
    const data = await fetchMetrics(controller.signal);
    render(data);
    setStatus("онлайн", true);
  } catch (e) {
    if (controller.signal.aborted) {
      return;
    }
    setStatus(e instanceof Error ? e.message : "ошибка", false);
  }
}

function startPolling(): void {
  const controller = new AbortController();
  void tick(controller);
  const id = window.setInterval(() => void tick(controller), POLL_MS);
  window.addEventListener("beforeunload", () => {
    controller.abort();
    window.clearInterval(id);
  });
}

startPolling();
