import numpy as np
from colormap_utils import red_purple_colormap


class PointCloudVisualizer:
    def __init__(self, gl_widget, reverse=False):
        self.widget = gl_widget
        self.reverse = reverse

    def update_visualization(self, nppc):
        if nppc is None or len(nppc) == 0:
            return False
        nppc = self.filter_point_cloud(nppc)
        self.clear_visualization()
        if nppc is None or len(nppc) == 0:
            self.widget.set_pointcloud(np.empty((0, 3)), np.empty((0, 3)))
            return False
        z = nppc[:, 2]
        colors = red_purple_colormap(z, z_min=float(np.min(z)), z_max=float(np.max(z)), reverse=self.reverse)
        self.widget.set_pointcloud(nppc, colors)
        self.widget.reset_view_front_fit()
        return True

    def clear_visualization(self):
        self.widget.clear_pointcloud()

    def filter_point_cloud(self, nppc):
        return nppc[~np.isnan(nppc).any(axis=1)]
