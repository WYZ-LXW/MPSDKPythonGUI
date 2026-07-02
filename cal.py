import numpy as np

# # 创建一个 3 维数组
# arr = np.random.rand(2, 3, 4)
# print(arr,"111")
#
# # 取第一个维度的第一个，等价于 arr[0, :, :]
# print(arr[0, ...], "222")
#
# # 取最后一个维度的第二个元素，等价于 arr[:, :, 1]
# print(arr[..., 1])


# # 新数据：第0列完好
# points_np = np.array([
#     [1.0, 2.0, 3.0],
#     [4.0, np.nan, 6.0],
# ])
#
# # 运行 ~np.any(..., axis=0)
# clean_cols = ~np.any(np.isnan(points_np), axis=0)
# print(clean_cols)
# # 结果会是：[True, False, False]
# # 解释：第0列是好的，第1列有空洞，第2列有空洞。
#
# # 如果用这个结果去筛选：
# # print(points_np[:, [True, False, False]])
# # 输出：
# # [[1.]
# #  [4.]]
# # 只保留了第0列！


import open3d as o3d
import numpy as np

# ===================== 步骤1：创建测试点云（源点云+目标点云） =====================
# 生成目标点云（1000个随机点）
np.random.seed(0)
target_points = np.random.uniform(-5, 5, (1000, 3))
target = o3d.geometry.PointCloud()
target.points = o3d.utility.Vector3dVector(target_points)
target.paint_uniform_color([0, 1, 0])  # 目标点云设为绿色

# 生成源点云：目标点云平移（x+1, y+1, z+1）+ 轻微旋转
source_points = target_points.copy()
# 构造旋转矩阵（绕z轴旋转10度）
theta = np.radians(10)
rot_matrix = np.array([
    [np.cos(theta), -np.sin(theta), 0],
    [np.sin(theta), np.cos(theta), 0],
    [0, 0, 1]
])
# 应用旋转+平移
source_points = source_points @ rot_matrix.T  # 旋转
source_points += [1, 1, 1]                   # 平移（x+1, y+1, z+1）
source = o3d.geometry.PointCloud()
source.points = o3d.utility.Vector3dVector(source_points)
source.paint_uniform_color([1, 0, 0])  # 源点云设为红色

# ===================== 步骤2：ICP配准 =====================
# 1. 预处理：下采样（减少点数量，提升速度）+ 计算法向量（点到面ICP需要）
source_down = source.voxel_down_sample(voxel_size=0.1)
target_down = target.voxel_down_sample(voxel_size=0.1)
source_down.estimate_normals(search_param=o3d.geometry.KDTreeSearchParamKNN(knn=20))
target_down.estimate_normals(search_param=o3d.geometry.KDTreeSearchParamKNN(knn=20))

# 2. 定义ICP参数
max_corr_dist = 0.5  # 最大对应点距离（根据点云尺度调整，比如0.1~1.0）
init_transform = np.eye(4)  # 初始变换矩阵（单位矩阵）
# 误差估计方法：点到面（精度更高）
estimation = o3d.pipelines.registration.TransformationEstimationPointToPlane()
# 迭代停止条件：最大迭代次数30，误差阈值1e-6
criteria = o3d.pipelines.registration.ICPConvergenceCriteria(
    max_iteration=30,
    relative_fitness=1e-6,
    relative_rmse=1e-6
)

# 3. 执行ICP配准
reg_result = o3d.pipelines.registration.registration_icp(
    source_down, target_down, max_corr_dist,
    init_transform, estimation, criteria
)

# ===================== 步骤3：应用变换+可视化 =====================
# 打印配准结果
print("配准后变换矩阵：\n", reg_result.transformation)
print("配准重合度（fitness）：", reg_result.fitness)
print("内点RMSE：", reg_result.inlier_rmse)

# 将源点云应用配准后的变换矩阵
source_registered = source.transform(reg_result.transformation)
source_registered.paint_uniform_color([0, 0, 1])  # 配准后的源点云设为蓝色

# 可视化：目标点云（绿）+ 原始源点云（红）+ 配准后源点云（蓝）
o3d.visualization.draw_geometries(
    [target, source, source_registered],
    window_name="ICP Registration Result",
    width=800, height=600
)
