function syncGraphicsMonitor() {
  const overlay=main.querySelector('[data-graphics-osd]');
  if (!overlay) return;
  const mode=fields.stats[2].indexOf(params().stats);
  // Fixed preview samples for the launcher. The running game reads metrics.c.
  const base='60.0 FPS    16.67 MS';
  const low='1% LOW 32';
  const timing=low+'   MAX 31.3 MS';
  const lines=[
    [], ['60.0 FPS'],
    [base,timing,'SPEED 1.00X WINDOW 60.0 FPS','GPU 2X 8SCN 352DR 0SW',
      'RENDER 6.4 MS PRESENT 0.8 MS','CPU 24% THREADS 12','AUDIO 23 MS Q 0 UNDERRUN'],
    [base,timing],
    [base,'CPU APP   12.4%','GPU 2X    352 DRAWS','RENDER    6.40 MS','PRESENT   0.80 MS'],
    [base,low],
  ][mode]??[];
  overlay.dataset.profile=String(mode);
  overlay.replaceChildren(...lines.map(line=>{
    const row=document.createElement('div');
    row.textContent=line;
    return row;
  }));
  if (mode===3) {
    overlay.insertAdjacentHTML('beforeend','<svg viewBox="0 0 160 30" aria-hidden="true">'
      +'<path stroke="#ffffff34" d="M0 10H160 M0 20H160"/>'
      +'<path fill="none" stroke="currentColor" stroke-width="1.5" d="M0 20L12 20 15 18 18 21 24 20 32 20 35 14 38 21 44 20 68 20 71 19 75 20 90 20 93 11 96 21 100 19 106 20 114 20 117 17 120 20 146 20 149 18 152 20 160 20"/></svg>');
  }
  overlay.hidden=!lines.length;
  syncMonitorPosition(overlay);
}
