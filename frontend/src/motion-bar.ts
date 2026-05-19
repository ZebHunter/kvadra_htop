export class MotionBar extends HTMLElement {
  static readonly observedAttributes = ["value"];

  connectedCallback(): void {
    if (!this.querySelector(".fill")) {
      const fill = document.createElement("div");
      fill.className = "fill";
      this.appendChild(fill);
    }
    this.sync();
  }

  attributeChangedCallback(): void {
    this.sync();
  }

  set value(n: number) {
    this.setAttribute("value", String(Math.max(0, Math.min(100, n))));
  }

  get value(): number {
    return Number(this.getAttribute("value") ?? "0");
  }

  private sync(): void {
    const v = Math.max(0, Math.min(100, this.value));
    this.style.setProperty("--value", v.toFixed(2));
    const label = this.getAttribute("label") ?? "progress";
    this.setAttribute("role", "progressbar");
    this.setAttribute("aria-valuemin", "0");
    this.setAttribute("aria-valuemax", "100");
    this.setAttribute("aria-valuenow", String(v));
    this.setAttribute("aria-label", label);
  }
}

if (!customElements.get("motion-bar")) {
  customElements.define("motion-bar", MotionBar);
}
