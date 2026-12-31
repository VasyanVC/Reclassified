const stickPreviewRadians = Math.PI / 180;

function advanceStickPreview(view, movement, look, gainX, gainY, dt) {
  // These stock rates match the observed full-tilt gameplay camera before its pitch limit.
  view.yaw = (view.yaw + look[0] * gainX * 255 * stickPreviewRadians * dt) % (2 * Math.PI);
  const pitchLimit = 55 * stickPreviewRadians;
  view.pitch = Math.max(-pitchLimit, Math.min(pitchLimit,
    view.pitch - look[1] * gainY * 97 * stickPreviewRadians * dt));
  // Movement is relative to the view heading. Its scale is illustrative.
  const distance = 4 * dt;
  const sine = Math.sin(view.yaw);
  const cosine = Math.cos(view.yaw);
  view.x += (movement[0] * cosine - movement[1] * sine) * distance;
  view.z -= (movement[0] * sine + movement[1] * cosine) * distance;
}

function paintStickPreview(canvas, view) {
  const ctx = canvas.getContext('2d');
  if (!ctx || !canvas.width || !canvas.height) return;
  const {width, height} = canvas;
  const centerX = width / 2;
  const centerY = height / 2;
  const focal = height * .9;
  const near = .2;
  const horizon = Math.max(0, Math.min(height, centerY + focal * Math.tan(view.pitch)));
  const sinYaw = Math.sin(view.yaw);
  const cosYaw = Math.cos(view.yaw);
  const sinPitch = Math.sin(view.pitch);
  const cosPitch = Math.cos(view.pitch);
  const toCamera = ([x, y, z]) => {
    const dx = x - view.x;
    const dy = y - 1.6;
    const dz = z - view.z;
    const depth = dx * sinYaw + dz * cosYaw;
    return [dx * cosYaw - dz * sinYaw, dy * cosPitch - depth * sinPitch,
      dy * sinPitch + depth * cosPitch];
  };
  const toScreen = ([x, y, z]) => [centerX + x * focal / z, centerY - y * focal / z];
  const intersection = (a, b) => {
    const t = (near - a[2]) / (b[2] - a[2]);
    return [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, near];
  };
  function line(from, to, color) {
    let a = toCamera(from);
    let b = toCamera(to);
    if (a[2] < near && b[2] < near) return;
    if (a[2] < near) a = intersection(a, b);
    if (b[2] < near) b = intersection(a, b);
    ctx.beginPath();
    ctx.moveTo(...toScreen(a));
    ctx.lineTo(...toScreen(b));
    ctx.strokeStyle = color;
    ctx.stroke();
  }
  function surface(vertices, color, stroke) {
    const camera = vertices.map(toCamera);
    const points = [];
    for (const [index, b] of camera.entries()) {
      const a = camera[(index + camera.length - 1) % camera.length];
      if ((a[2] < near) !== (b[2] < near)) points.push(intersection(a, b));
      if (b[2] >= near) points.push(b);
    }
    if (points.length < 3) return;
    ctx.beginPath();
    ctx.moveTo(...toScreen(points[0]));
    for (const point of points.slice(1)) ctx.lineTo(...toScreen(point));
    ctx.closePath();
    ctx.fillStyle = color;
    ctx.fill();
    if (stroke) {
      ctx.strokeStyle = stroke;
      ctx.stroke();
    }
  }

  const sky = ctx.createLinearGradient(0, 0, 0, height);
  sky.addColorStop(0, '#15191f');
  sky.addColorStop(Math.max(.01, horizon / height), '#49505a');
  sky.addColorStop(1, '#49505a');
  ctx.fillStyle = sky;
  ctx.fillRect(0, 0, width, height);
  const ground = ctx.createLinearGradient(0, horizon, 0, height + 1);
  ground.addColorStop(0, '#36383a');
  ground.addColorStop(1, '#1b1d20');
  ctx.fillStyle = ground;
  ctx.fillRect(0, horizon, width, height - horizon);
  ctx.lineWidth = Math.max(1, height / 300);
  const baseX = Math.floor(view.x / 2) * 2;
  const baseZ = Math.floor(view.z / 2) * 2;
  for (let offset = -32; offset <= 32; offset += 2) {
    const x = baseX + offset;
    const z = baseZ + offset;
    line([x, 0, baseZ - 32], [x, 0, baseZ + 32], x % 8 ? '#44464a' : '#84634b');
    line([baseX - 32, 0, z], [baseX + 32, 0, z], z % 8 ? '#44464a' : '#84634b');
    if (x % 4 === 0) line([x, 4, baseZ - 32], [x, 4, baseZ + 32], '#626872');
    if (z % 4 === 0) line([baseX - 32, 4, z], [baseX + 32, 4, z], '#626872');
  }

  // Stable, repeating landmarks provide depth and parallax at any position.
  const landmarks = [];
  const tileX = Math.floor(view.x / 8);
  const tileZ = Math.floor(view.z / 8);
  for (let row = tileZ - 3; row <= tileZ + 3; row++) {
    for (let column = tileX - 3; column <= tileX + 3; column++) {
      const x = column * 8 + (row % 2 ? 5.5 : 2.5);
      const z = row * 8 + 4.5;
      const depth = toCamera([x, 1, z])[2];
      if (depth > -1) landmarks.push({x, z, depth});
    }
  }
  landmarks.sort((a, b) => b.depth - a.depth);
  for (const {x, z} of landmarks) {
    const corners = [[x - .7, z - .7], [x + .7, z - .7], [x + .7, z + .7], [x - .7, z + .7]];
    const colors = ['#525961', '#41474d', '#353a3f', '#4b5055'];
    for (const [i, [x1, z1]] of corners.entries()) {
      const [x2, z2] = corners[(i + 1) % corners.length];
      if ((x2 - x1) * (view.z - z1) - (z2 - z1) * (view.x - x1) >= 0) continue;
      surface([[x1, 0, z1], [x2, 0, z2], [x2, 1.25, z2], [x1, 1.25, z1]],
        colors[i], '#73777a');
      surface([[x1, .85, z1], [x2, .85, z2], [x2, .99, z2], [x1, .99, z1]], '#f5a45c');
    }
    surface(corners.map(([x, z]) => [x, 1.25, z]), '#626970', '#82878a');
  }

  const mark = Math.max(4, height * .027);
  ctx.beginPath();
  ctx.moveTo(centerX - mark, centerY);
  ctx.lineTo(centerX + mark, centerY);
  ctx.moveTo(centerX, centerY - mark);
  ctx.lineTo(centerX, centerY + mark);
  ctx.strokeStyle = '#f6bb86';
  ctx.stroke();
}
