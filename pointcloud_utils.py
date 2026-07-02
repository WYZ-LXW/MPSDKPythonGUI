# pointcloud_utils.py
import math
from typing import Tuple

import numpy as np


def compute_bounds(points: np.ndarray) -> Tuple[np.ndarray, np.ndarray, float]:
    """
    计算点云包围盒:
    - 返回 center(3,), half_extents(3,), radius(float)
    - 对 NaN 做过滤；无效时返回默认边界
    """
    if points is None:
        center = np.array([0.0, 0.0, 0.0], dtype=np.float32)
        half = np.array([1.0, 1.0, 1.0], dtype=np.float32)
        return center, half, float(np.linalg.norm(half))

    pts = np.asarray(points, dtype=np.float32).reshape(-1, 3)
    mask = np.isfinite(pts).all(axis=1)
    if not np.any(mask):
        center = np.array([0.0, 0.0, 0.0], dtype=np.float32)
        half = np.array([1.0, 1.0, 1.0], dtype=np.float32)
        return center, half, float(np.linalg.norm(half))

    valid = pts[mask]
    pmin = valid.min(axis=0)
    pmax = valid.max(axis=0)
    center = (pmin + pmax) * 0.5
    half = np.maximum((pmax - pmin) * 0.5, 1e-6)
    radius = float(np.linalg.norm(half))
    return center.astype(np.float32), half.astype(np.float32), radius


def compute_fit_distance(
    vfov_deg: float,
    aspect: float,
    half_extents: np.ndarray,
    margin_ratio: float = 1.10,
) -> float:
    """
    基于垂直FOV与宽高比，估算使包围盒完整进入视野所需距离。
    注意：aspect 取 max(1.0, aspect) 以避免极端纵向长条窗口导致的数值不稳定。
    """
    aspect = max(1.0, float(aspect))
    vfov_rad = math.radians(max(1e-3, float(vfov_deg)))
    hfov_rad = 2.0 * math.atan(math.tan(vfov_rad * 0.5) * aspect)

    hx, hy, hz = float(half_extents[0]), float(half_extents[1]), float(half_extents[2])
    d_y = hy * margin_ratio / max(1e-6, math.tan(vfov_rad * 0.5))
    d_x = hx * margin_ratio / max(1e-6, math.tan(hfov_rad * 0.5))

    d = max(d_x, d_y, hz * 2.0)  # 给Z方向留余量
    if not math.isfinite(d) or d <= 0.0:
        d = 3.0
    return d


def compute_depth_range(
    distance: float,
    radius: float,
    min_near: float = 0.01,
    base_far: float = 100.0,
) -> Tuple[float, float]:
    """
    基于观察距离与场景半径，给出建议 near/far，尽量避免裁剪。
    """
    distance = float(distance)
    radius = float(radius)
    near = max(min_near, distance * 0.01)
    far = max(base_far, distance + 3.0 * radius)
    return near, far