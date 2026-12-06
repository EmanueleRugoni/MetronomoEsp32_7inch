# Rasterizzatore con z-buffer (proiezione ortografica) per anteprime affidabili
import numpy as np
from numba import njit
from PIL import Image

@njit(cache=True)
def _raster(P, F, C, W, H, img, zb):
    for k in range(F.shape[0]):
        a = P[F[k, 0]]; b = P[F[k, 1]]; c = P[F[k, 2]]
        minx = max(int(min(a[0], b[0], c[0])), 0); maxx = min(int(max(a[0], b[0], c[0])) + 1, W - 1)
        miny = max(int(min(a[1], b[1], c[1])), 0); maxy = min(int(max(a[1], b[1], c[1])) + 1, H - 1)
        den = (b[1] - c[1]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[1] - c[1])
        if abs(den) < 1e-12:
            continue
        for y in range(miny, maxy + 1):
            for x in range(minx, maxx + 1):
                px = x + 0.5; py = y + 0.5
                w0 = ((b[1] - c[1]) * (px - c[0]) + (c[0] - b[0]) * (py - c[1])) / den
                w1 = ((c[1] - a[1]) * (px - c[0]) + (a[0] - c[0]) * (py - c[1])) / den
                w2 = 1.0 - w0 - w1
                if w0 >= -1e-6 and w1 >= -1e-6 and w2 >= -1e-6:
                    z = w0 * a[2] + w1 * b[2] + w2 * c[2]
                    if z < zb[y, x]:
                        zb[y, x] = z
                        img[y, x, 0] = C[k, 0]; img[y, x, 1] = C[k, 1]; img[y, x, 2] = C[k, 2]

def rot(elev, azim):
    e, a = np.radians(elev), np.radians(azim)
    Rz = np.array([[np.cos(a), -np.sin(a), 0], [np.sin(a), np.cos(a), 0], [0, 0, 1]])
    Rx = np.array([[1, 0, 0], [0, np.cos(e), -np.sin(e)], [0, np.sin(e), np.cos(e)]])
    return Rx @ Rz

def render(items, elev, azim, W=1400, H=1000, bg=(255, 255, 255), light=(0.4, 0.5, 0.75), margin=0.08):
    """items: lista (vertici Nx3 in coordinate mondo con z verso l'alto, facce, colore rgb 0..1)"""
    R = rot(elev, azim)
    allv = []; allf = []; allc = []; off = 0
    L = np.array(light, float); L /= np.linalg.norm(L)
    for v, f, col in items:
        vv = v @ R.T
        p = vv[f]
        n = np.cross(p[:, 1] - p[:, 0], p[:, 2] - p[:, 0]); n /= (np.linalg.norm(n, axis=1)[:, None] + 1e-12)
        s = 0.35 + 0.65 * np.abs(n @ L)
        allc.append(np.clip(np.array(col)[None, :] * s[:, None], 0, 1))
        allv.append(vv); allf.append(f + off); off += len(vv)
    V = np.vstack(allv); Fc = np.vstack(allf); Cc = np.vstack(allc)
    # schermo: x -> destra, z(mondo ruotato) -> su, y -> profondità
    sx, sy, depth = V[:, 0], V[:, 2], V[:, 1]
    lo = np.array([sx.min(), sy.min()]); hi = np.array([sx.max(), sy.max()])
    scale = min(W * (1 - 2 * margin) / (hi[0] - lo[0]), H * (1 - 2 * margin) / (hi[1] - lo[1]))
    cx = (sx - (lo[0] + hi[0]) / 2) * scale + W / 2
    cy = H / 2 - (sy - (lo[1] + hi[1]) / 2) * scale
    P = np.c_[cx, cy, depth].astype(np.float64)
    img = np.empty((H, W, 3), np.uint8); img[:] = bg
    zb = np.full((H, W), np.inf)
    _raster(P, Fc.astype(np.int64), (Cc * 255).astype(np.uint8), W, H, img, zb)
    # contorni: dove la profondità salta
    d = np.where(np.isfinite(zb), zb, 1e9)
    edge = (np.abs(np.diff(d, axis=0, prepend=d[:1])) > 3) | (np.abs(np.diff(d, axis=1, prepend=d[:, :1])) > 3)
    img[edge] = (img[edge] * 0.35).astype(np.uint8)
    return Image.fromarray(img)
