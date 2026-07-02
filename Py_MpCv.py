import numpy as np
from matplotlib import pyplot as plt
import cv2
import open3d as o3d


# 20260226 获取二值图的函数（z）
def utils_get_bin_img(nppc, w, h, z_max=float('inf'), z_min=-float('inf')):
    point_cloud_numpy_z = nppc[:, 2]
    point_cloud_numpy_z_range_check = np.where(((point_cloud_numpy_z > z_min) & (point_cloud_numpy_z < z_max)), 255, 0)
    return point_cloud_numpy_z_range_check.astype(np.uint8).reshape(h, w)

# todo 20260228 不确定返回是否正确
def utils_get_colors_from_points_z(points_array):
    """
    提取Numpy3D数组的Z值，并利用matpolit的cm模块进行颜色映射，返回一个归一化的颜色数组
    这里传入的是形状N*3，并且进行过去除空置值处理

    Args:
        points_array (_type_): 3D点数组numpy

    Returns:
        _type_: 颜色数组
    """
    points_z = points_array[:,2]
    cmap = plt.get_cmap('nipy_spectral')
    colors_flat = cmap(points_z)  # RGBA格式，0~1浮点型

    # 转换为OpenCV格式：删除Alpha+转uint8+RGB→BGR
    colors_flat = np.delete(colors_flat, -1, axis=1)  # 删除Alpha通道
    colors_flat = (colors_flat * 255).astype(np.uint8)  # 转0~255 uint8
    colors_flat = colors_flat[:, [2, 1, 0]]  # RGB→BGR（OpenCV默认BGR）

    return colors_flat



# 20260123 新版获取colormap的方式  20260228 todo 这里可能还得再看看，不同使用场景
def Uitls_GetColors(pointsz, use_normalize=True, nan_fill_color=[128, 128, 128]):
    """
    提取数组的Z值并做颜色映射，保留原始形状，适配OpenCV显示（uint8/0-255）
    Args:
        pointsz (np.ndarray): 输入数组（一维/二维，允许含NaN，如深度图的H×W矩阵）
        use_normalize (bool): 是否归一化（推荐True），默认True
        nan_fill_color (list): NaN位置填充的BGR颜色（OpenCV默认BGR，[128,128,128]=灰色）
    Returns:
        np.ndarray: 颜色数组（和输入同形状+3通道，uint8类型，值0-255，BGR格式）
    """
    # 1. 备份原始形状，统一展平处理（兼容一维/二维输入）
    original_shape = pointsz.shape  # 这里传入的时候已经是一维了好像
    points_flat = pointsz.ravel()  # 展平为一维

    # 2. 标记NaN位置（保留位置，不删除）
    nan_mask = np.isnan(points_flat)  # 这里是超范围的点会被标记为nan（上一步已经处理了） 20260228补充，不一定每个函数都处理，后续再看这里
    non_nan_mask = ~nan_mask
    non_nan_vals = points_flat[non_nan_mask]

    # 测试
    print("original_shape:", original_shape)
    print("points_flat_shape:", points_flat)
    print("points_flat:", points_flat)
    print("nan_mask:", nan_mask)
    print("nan_vals:", points_flat[nan_mask])
    # print("原始NaN位置", np.where(np.isnan(pointsz)))

    print("np.where(np.isnan(pointsz))[0]:", np.where(np.isnan(pointsz))[0])
    # print("x位置 ", np.where(np.isnan(pointsz))[0][2]//2472,"y位置 ", np.where(np.isnan(pointsz))[0][2]%2472)
    # print("nan_vals849:", points_flat[np.where(np.isnan(pointsz))[0][2]])

    # 3. 处理空值情况（全是NaN）
    if len(non_nan_vals) == 0:
        normalized_flat = np.zeros_like(points_flat, dtype=np.float64)
    else:
        z_min = np.min(non_nan_vals)
        z_max = np.max(non_nan_vals)

        print("z_min:", z_min)
        print("z_max:", z_max)
        # 方法3：直接在原始输入数组中找（更通用）
        z_max_positions = np.where(pointsz == z_max)
        print("z_max 在原始数组中的位置:", z_max_positions)
        if len(z_max_positions[0]) > 0:
            for i in range(len(z_max_positions[0])):
                if len(original_shape) == 2:
                    print(f"  位置 {i + 1}: y={z_max_positions[0][i]}, x={z_max_positions[1][i]}")
                else:
                    print(f"  位置 {i + 1}: 索引={z_max_positions[0][i]}")

        # 4. 归一化/非归一化分支（核心：只处理非NaN值）
        if use_normalize:
            # 归一化：缩放到0~1（浮点型，适配cmap）
            if z_max == z_min:
                normalized_flat = np.zeros_like(points_flat, dtype=np.float64)
            else:
                normalized_flat = np.full_like(points_flat, np.nan, dtype=np.float64)
                normalized_flat[non_nan_mask] = (non_nan_vals - z_min) / (z_max - z_min)
        else:
            # 非归一化：直接使用原始值（需缩放到0~1适配cmap）
            if z_max == z_min:
                normalized_flat = np.zeros_like(points_flat, dtype=np.float64)
            else:
                normalized_flat = np.full_like(points_flat, np.nan, dtype=np.float64)
                # 源值可能超出0~1，强制缩放到0~1（否则cmap会截断）
                normalized_flat[non_nan_mask] = (non_nan_vals - np.min(non_nan_vals)) / (
                        np.max(non_nan_vals) - np.min(non_nan_vals))

    # 5. 颜色映射（cmap只认0~1浮点型）
    cmap = plt.get_cmap('nipy_spectral')
    colors_flat = cmap(normalized_flat)  # RGBA格式，0~1浮点型

    # 6. 处理NaN位置的颜色（填充指定色）
    colors_flat[nan_mask] = np.array(nan_fill_color + [1.0]) / 255.0  # 加Alpha通道

    # 7. 转换为OpenCV格式：删除Alpha+转uint8+RGB→BGR
    colors_flat = np.delete(colors_flat, -1, axis=1)  # 删除Alpha通道
    colors_flat = (colors_flat * 255).astype(np.uint8)  # 转0~255 uint8
    colors_flat = colors_flat[:, [2, 1, 0]]  # RGB→BGR（OpenCV默认BGR）

    # 8. 还原为原始形状（二维输入→H×W×3，一维输入→N×3）
    # 这里有Bug,这里假定输入是二维的，其实输入是一维的，所以没有走到这里 FIXME 20260126
    if len(original_shape) == 2:
        color_array = colors_flat.reshape(original_shape[0], original_shape[1], 3)
    else:
        color_array = colors_flat

    return color_array


def show_img(img, mousecallback):
    cv2.namedWindow("mpdat", cv2.WINDOW_NORMAL)
    cv2.resizeWindow("mpdat", 800, 600)
    cv2.setMouseCallback("mpdat", mousecallback)
    cv2.imshow("mpdat", img)
    cv2.waitKey(0)
    # cv2.destroyWindow("mpdat")


def show_nppc(nppc, set_colors=False):
    """
    Open3D 的Vector3dVector不支持 NaN 值,必须先去除nan值
    np.where 对于二维数组，它会返回两个数组：第一个数组代表行索引，第二个数组代表列索引。
    points_clean = points_np[~np.any(np.isnan(points_np), axis=1)]
    """
    points_array = np.delete(nppc, np.where(np.isnan(nppc))[0], axis=0)
    # print(np.where(np.isnan(nppc))[0])        # nan 值的一维坐标
    # print(points_array, "output")
    # print(points_array.shape, "output shape")
    # 创建一个 Open3D 的点云几何对象。o3d.utility.Vector3dVector 是 Open3D 用来包装 NumPy 数组的标准方式，它会高效地将数据传递给 C++ 后端。
    pc = o3d.geometry.PointCloud()          # open3d可视化
    pc.points = o3d.utility.Vector3dVector(points_array)
    if set_colors:
        pc.colors = utils_get_colors_from_points_z(points_array)
    # draw_geometries : Open3D 提供的简单但功能强大的 3D 可视化窗口。它可以让你旋转、缩放、平移点云，是调试和展示的理想工具。
    o3d.visualization.draw_geometries([pc], mesh_show_back_face=True, width=800, height=600)



# ==============================
# 图像预处理
# ==============================
def Cv_MorphologyEx(img, winsize1, winsize2, wintype=cv2.MORPH_ELLIPSE, morph=cv2.MORPH_CLOSE):
    kernel = cv2.getStructuringElement(wintype, (winsize1, winsize2))  # 创建形态学操作的结构元素（核）
    return cv2.morphologyEx(img, morph, kernel)


# 测试函数（验证逻辑）
if __name__ == "__main__":
    # 模拟2D深度图（含NaN）
    test_z = np.array([[1.0, np.nan, 3.0], [4.0, 5.0, np.nan]])
    # 归一化显示（推荐）
    color_norm = Uitls_GetColors(test_z, use_normalize=True)
    print("归一化颜色数组（OpenCV格式）：")
    print("形状：", color_norm.shape)  # (2,3,3)
    print("类型：", color_norm.dtype)  # uint8
    print("值范围：", color_norm.min(), "~", color_norm.max())  # 0~255

    # 非归一化显示（源值）
    color_unnorm = Uitls_GetColors(test_z, use_normalize=False)
    print("\n非归一化颜色数组：")
    print("形状：", color_unnorm.shape)  # (2,3,3)
