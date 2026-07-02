import numpy as np


def _normalize(values, vmin=None, vmax=None, eps=1e-9):
    z = np.asarray(values, dtype=np.float32).reshape(-1)
    finite = np.isfinite(z)
    if vmin is None:
        vmin = float(np.min(z[finite])) if np.any(finite) else 0.0
    if vmax is None:
        vmax = float(np.max(z[finite])) if np.any(finite) else 1.0
    den = max(eps, float(vmax - vmin))
    t = (z - vmin) / den
    return np.clip(t, 0.0, 1.0).astype(np.float32)


def _hsv_to_rgb_unit_h(h):
    # h in [0,1], s=1, v=1, vectorized
    h = np.asarray(h, dtype=np.float32)
    h6 = (h * 6.0).astype(np.float32)
    i = np.floor(h6).astype(np.int32) % 6
    f = h6 - np.floor(h6)
    p = np.zeros_like(h, dtype=np.float32)
    q = 1.0 - f
    t = f

    r = np.choose(i, [1.0, q, p, p, t, 1.0]).astype(np.float32)
    g = np.choose(i, [t, 1.0, 1.0, q, p, p]).astype(np.float32)
    b = np.choose(i, [p, p, t, 1.0, 1.0, q]).astype(np.float32)
    return np.stack([r, g, b], axis=-1)


def red_purple_colormap(z_values, z_min=None, z_max=None, reverse=False):
    """
    将 z 映射为纯红(0°)→纯紫(≈300°) 的梯度，输出 (N,3) float32 in [0,1]
    z_min/z_max 不传则取当前数组的可见范围(min/max)。
    reverse=True 可反转梯度方向（纯紫→纯红）。
    """
    z = np.asarray(z_values, dtype=np.float32).reshape(-1)
    if z.size == 0:
        return np.empty((0, 3), dtype=np.float32)

    t = _normalize(z, vmin=z_min, vmax=z_max)
    if reverse:
        t = 1.0 - t

    h0 = 0.0
    h1 = 300.0 / 360.0
    h = h0 + t * (h1 - h0)
    rgb = _hsv_to_rgb_unit_h(h)
    return rgb.astype(np.float32)
