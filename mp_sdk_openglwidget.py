# -*- coding: utf-8 -*-
import sys
import time
import ctypes as ct
import numpy as np
import math
from typing import Tuple

from PyQt5.QtWidgets import QOpenGLWidget
from PyQt5.QtCore import Qt, QTimer, QPoint

# 使用 PyOpenGL 进行 GL 调用
from OpenGL.GL import (
    glClearColor, glClear, GL_COLOR_BUFFER_BIT, GL_DEPTH_BUFFER_BIT,
    glEnable, GL_DEPTH_TEST, GL_PROGRAM_POINT_SIZE, glPointSize,
    glGenVertexArrays, glBindVertexArray, glGenBuffers, glBindBuffer,
    glBufferData, GL_ARRAY_BUFFER, GL_STATIC_DRAW,
    glVertexAttribPointer, glEnableVertexAttribArray,
    GL_FLOAT, GL_FALSE, glUseProgram, glDrawArrays, GL_POINTS
)

from PyQt5.QtGui import QMatrix4x4, QOpenGLShaderProgram, QOpenGLShader, QVector3D, QVector2D

# 复用项目里的摄像机类（基于 QMatrix4x4）
from Camera import Camera, CameraMovement

# 新增文件：点云算法与工具函数
from pointcloud_utils import compute_bounds, compute_fit_distance, compute_depth_range


class MPPointCloudGLWidget(QOpenGLWidget):
    def __init__(self, parent=None):
        super().__init__(parent)
        # 交互
        self.setFocusPolicy(Qt.StrongFocus)
        self.setMouseTracking(True)

        # 摄像机
        self.camera = Camera()
        self.camera.Position.setZ(3.0)

        # OpenGL 资源句柄
        self._gl_ready = False
        self._vao = None
        self._vbo = None
        self._program = None
        self._u_projection = -1
        self._u_view = -1
        self._u_model = -1
        self._u_point_size = -1

        # 20250816新增屏幕空间移动
        self._u_pan = -1

        # 模型矩阵
        self._model = QMatrix4x4()
        self._projection = QMatrix4x4()
        self._near = 0.01
        self._far = 100.0

        # 数据
        self._points = np.empty((0, 3), dtype=np.float32)
        self._colors = np.empty((0, 3), dtype=np.float32)
        self._point_count = 0
        self._point_size = 2.0

        # 轨道/偏移（新增）
        self._model_center = np.array([0.0, 0.0, 0.0], dtype=np.float32)
        self._model_offset = QVector3D(0.0, 0.0, 0.0)
        self._orbit_distance = 3.0

        # 20250816新增屏幕空间偏移（NDC）
        self._pan_ndc = np.array([0.0,0.0],dtype=np.float32)

        # 交互状态
        self._last_pos = QPoint()
        self._last_time = time.time()

        # 定时刷新
        self._timer = QTimer(self)
        self._timer.setInterval(16)  # ~60fps
        self._timer.timeout.connect(self.update)
        self._timer.start()

    # ---------- 视图辅助 ----------
    # def reset_view_front_fit(self, margin_ratio: float = 1.10):
    #     """回正为正视图，并使点云完整进入视野。"""
    #     if self._point_count == 0:
    #         return

    #     center, half, radius = compute_bounds(self._points)

    #     # 将模型平移到以中心为原点，便于观察
    #     self._model.setToIdentity()
    #     self._model.translate(-center[0], -center[1], -center[2])

    #     # 重置相机朝向为正视图（沿 -Z 观察）
    #     self.camera.reset_front()

    #     # 计算需要的观察距离，使包围盒完整落入视野
    #     wh = self.size()
    #     aspect = max(1.0, float(wh.width()) / float(max(1, wh.height())))
    #     d = compute_fit_distance(self.camera.Zoom, aspect, half, margin_ratio)

    #     # 设置相机位置在 +Z 轴上，面向原点
    #     self.camera.Position.setX(0.0)
    #     self.camera.Position.setY(0.0)
    #     self.camera.Position.setZ(d)

    #     # 更新投影近平面/远平面，避免裁剪
    #     self._near, self._far = compute_depth_range(d, radius)
    #     self._projection.setToIdentity()
    #     self._projection.perspective(self.camera.Zoom, aspect, self._near, self._far)
    #     self.update()

    # 20250816修改显示视角
    # def reset_view_front_fit(self, margin_ratio: float = 1.10):
    #     """回正为正视图，并使点云完整进入视野。"""
    #     if self._point_count == 0:
    #         return
    #
    #     center, half, radius = compute_bounds(self._points)
    #
    #     # 记录中心与偏移，并刷新模型矩阵
    #     self._model_center = center
    #     self._model_offset = QVector3D(0.0, 0.0, 0.0)
    #     self._update_model_matrix()
    #
    #     # 重置相机朝向为正视图（沿 -Z 观察）
    #     self.camera.reset_front()
    #
    #     # 计算需要的观察距离，使包围盒完整落入视野
    #     wh = self.size()
    #     aspect = max(1.0, float(wh.width()) / float(max(1, wh.height())))
    #     d = compute_fit_distance(self.camera.Zoom, aspect, half, margin_ratio)
    #     if not np.isfinite(d) or d <= 0.01:
    #         d = 3.0
    #     self._orbit_distance = float(d)
    #
    #     # 设置相机位置为绕中心的轨道位置：Position = -Front * distance
    #     f = self.camera.Front
    #     self.camera.Position = QVector3D(-f.x() * self._orbit_distance,
    #                                      -f.y() * self._orbit_distance,
    #                                      -f.z() * self._orbit_distance)
    #
    #     # 更新投影近平面/远平面，避免裁剪
    #     self._near, self._far = compute_depth_range(self._orbit_distance, radius)
    #     self._projection.setToIdentity()
    #     self._projection.perspective(self.camera.Zoom, aspect, self._near, self._far)
    #     self.update()


    def reset_view_front_fit(self, margin_ratio: float = 1.10):
        """回正为正视图，并使点云完整进入视野（固定绕原点旋转）。"""
        if self._point_count == 0:
            return

        center, half, radius = compute_bounds(self._points)

        # 固定绕世界原点(0,0,0)旋转；模型不再搬到中心
        self._model_center = np.array([0.0, 0.0, 0.0], dtype=np.float32)
        self._model_offset = QVector3D(0.0, 0.0, 0.0)
        self._update_model_matrix()

        # 相机朝 -Z，目标为原点
        self.camera.reset_front()

        # 基于点云尺寸计算轨道半径，但不平移模型
        wh = self.size()
        aspect = max(1.0, float(wh.width()) / float(max(1, wh.height())))
        d = compute_fit_distance(self.camera.Zoom, aspect, half, margin_ratio)
        if not np.isfinite(d) or d <= 0.01:
            d = 3.0
        self._orbit_distance = float(d)

        # 轨道位置：Position = -Front * distance，确保视线穿过原点
        f = self.camera.Front
        self.camera.Position = QVector3D(-f.x() * self._orbit_distance,
                                         -f.y() * self._orbit_distance,
                                         -f.z() * self._orbit_distance)

        # 清零屏幕空间平移
        self._pan_ndc[:] = 0.0

        # 更新投影
        self._near, self._far = compute_depth_range(self._orbit_distance, radius)
        self._projection.setToIdentity()
        self._projection.perspective(self.camera.Zoom, aspect, self._near, self._far)
        self.update()


    # def _update_model_matrix(self):
    #     """根据 _model_center 和 _model_offset 更新模型矩阵"""
    #     self._model.setToIdentity()
    #     # 将点云中心搬到原点后，再应用屏幕拖拽产生的世界坐标偏移
    #     tx = float(-self._model_center[0]) + self._model_offset.x()
    #     ty = float(-self._model_center[1]) + self._model_offset.y()
    #     tz = float(-self._model_center[2]) + self._model_offset.z()
    #     self._model.translate(tx, ty, tz)

    def _update_model_matrix(self):
        """根据 _model_offset 更新模型矩阵（绕原点旋转）。"""
        self._model.setToIdentity()
        self._model.translate(self._model_offset.x(),
                              self._model_offset.y(),
                              self._model_offset.z())

    # ---------- 公共 API ----------
    def set_pointcloud(self, points: np.ndarray, colors: np.ndarray = None, point_size: float = None):
        """设置点云数据
        points: (N,3) float 或可转换为 float32
        colors: (N,3) float in [0,1]；若为 None 则使用白色
        """
        if points is None or len(points) == 0:
            self._points = np.empty((0, 3), dtype=np.float32)
            self._colors = np.empty((0, 3), dtype=np.float32)
            self._point_count = 0
            self.update()
            return

        points = np.asarray(points, dtype=np.float32).reshape(-1, 3)
        if colors is None:
            colors = np.ones((points.shape[0], 3), dtype=np.float32)
        else:
            colors = np.asarray(colors, dtype=np.float32).reshape(-1, 3)
            if colors.max() > 1.0:
                # 兼容 0-255 颜色输入
                colors = np.clip(colors / 255.0, 0.0, 1.0).astype(np.float32)

        n = min(points.shape[0], colors.shape[0])
        self._points = points[:n]
        self._colors = colors[:n]
        self._point_count = n

        if point_size is not None:
            self._point_size = float(point_size)

        if self._gl_ready and self._vbo is not None and self._vao is not None:
            # 将数据更新到 GPU
            self.makeCurrent()
            try:
                self._upload_gpu()
            finally:
                self.doneCurrent()

        self.update()

    def clear_pointcloud(self):
        self.set_pointcloud(np.empty((0, 3), dtype=np.float32), np.empty((0, 3), dtype=np.float32))

    def set_point_size(self, size: float):
        self._point_size = max(1.0, float(size))
        self.update()

    # ---------- OpenGL 生命周期 ----------
    def initializeGL(self):
        glEnable(GL_DEPTH_TEST)
        glEnable(GL_PROGRAM_POINT_SIZE)
        glPointSize(self._point_size)
        glClearColor(0.1, 0.1, 0.12, 1.0)

        # 编译着色器
        self._program = QOpenGLShaderProgram(self)
        # vert_src = """
        # #version 450 core
        # layout(location = 0) in vec3 aPos;
        # layout(location = 1) in vec3 aColor;
        #
        # uniform mat4 uProjection;
        # uniform mat4 uView;
        # uniform mat4 uModel;
        # uniform float uPointSize;
        #
        # uniform vec2 uPan;          //屏幕空间移动
        #
        # out vec3 vColor;
        #
        # void main()
        # {
        #     gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
        #     gl_Position.xy += uPan * clip.w;           //屏幕空间移动
        #     gl_Position = clip;
        #     vColor = aColor;
        #     gl_PointSize = uPointSize;
        # }
        # """


        vert_src = """
        #version 450 core
        layout(location = 0) in vec3 aPos;
        layout(location = 1) in vec3 aColor;

        uniform mat4 uProjection;
        uniform mat4 uView;
        uniform mat4 uModel;
        uniform float uPointSize;
        uniform vec2 uPan;          // 屏幕空间移动（NDC）

        out vec3 vColor;

        void main()
        {
            vec4 clip = uProjection * uView * uModel * vec4(aPos, 1.0);
            clip.xy += uPan * clip.w; // NDC 偏移换算回 clip-space
            gl_Position = clip;
            vColor = aColor;
            gl_PointSize = uPointSize;
        }
        """

        frag_src = """
        #version 330 core
        in vec3 vColor;
        out vec4 FragColor;
        void main()
        {
            FragColor = vec4(vColor, 1.0);
        }
        """

        if not self._program.addShaderFromSourceCode(QOpenGLShader.Vertex, vert_src):
            raise RuntimeError("Vertex shader compile failed: " + self._program.log())
        if not self._program.addShaderFromSourceCode(QOpenGLShader.Fragment, frag_src):
            raise RuntimeError("Fragment shader compile failed: " + self._program.log())
        if not self._program.link():
            raise RuntimeError("Shader program link failed: " + self._program.log())

        self._program.bind()
        self._u_projection = self._program.uniformLocation("uProjection")
        self._u_view = self._program.uniformLocation("uView")
        self._u_model = self._program.uniformLocation("uModel")
        self._u_point_size = self._program.uniformLocation("uPointSize")
        self._u_pan = self._program.uniformLocation("uPan")         # 20250816新增屏幕空间移动

        # VAO/VBO
        vao = (ct.c_uint * 1)()
        vbo = (ct.c_uint * 1)()
        glGenVertexArrays(1, vao)
        glGenBuffers(1, vbo)
        self._vao = vao[0]
        self._vbo = vbo[0]

        # 初始化一次顶点属性格式（位置 + 颜色，交错排列）
        glBindVertexArray(self._vao)
        glBindBuffer(GL_ARRAY_BUFFER, self._vbo)
        stride = 6 * 4  # 6 floats * 4 bytes
        glEnableVertexAttribArray(0)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, ct.c_void_p(0))
        glEnableVertexAttribArray(1)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, ct.c_void_p(12))
        glBindVertexArray(0)

        # 设置默认矩阵
        self._model.setToIdentity()
        self._gl_ready = True

        # 若初始化前已设置数据，这里补一次传输
        if self._point_count > 0:
            self._upload_gpu()

    def resizeGL(self, w, h):
        aspect = max(1.0, float(w) / float(max(1, h)))
        self._projection.setToIdentity()
        self._projection.perspective(self.camera.Zoom, aspect, self._near, self._far)

    def paintGL(self):
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)
        if self._program is None:
            return

        self._program.bind()

        # 更新 view/projection 矩阵
        view = self.camera.getViewMatrix()
        self._program.setUniformValue(self._u_projection, self._projection)
        self._program.setUniformValue(self._u_view, view)
        self._program.setUniformValue(self._u_model, self._model)
        self._program.setUniformValue(self._u_point_size, float(self._point_size))
        self._program.setUniformValue(self._u_pan, QVector2D(float(self._pan_ndc[0]),float(self._pan_ndc[1])))

        if self._point_count > 0 and self._vao is not None:
            glBindVertexArray(self._vao)
            glDrawArrays(GL_POINTS, 0, self._point_count)
            glBindVertexArray(0)

    # ---------- 交互 ----------
    def keyPressEvent(self, event):
        now = time.time()
        dt = max(0.0, min((now - self._last_time), 0.05))  # 限制最大步长
        self._last_time = now

        key = event.key()
        if key == Qt.Key_W:
            self.camera.processKeyBoard(CameraMovement.FORWARD, dt * 1000.0)
        elif key == Qt.Key_S:
            self.camera.processKeyBoard(CameraMovement.BACKWARD, dt * 1000.0)
        elif key == Qt.Key_A:
            self.camera.processKeyBoard(CameraMovement.LEFT, dt * 1000.0)
        elif key == Qt.Key_D:
            self.camera.processKeyBoard(CameraMovement.RIGHT, dt * 1000.0)
        elif key == Qt.Key_Plus or key == Qt.Key_Equal:
            self._point_size = min(self._point_size + 1.0, 20.0)
        elif key == Qt.Key_Minus or key == Qt.Key_Underscore:
            self._point_size = max(self._point_size - 1.0, 1.0)
        # 在 keyPressEvent 中添加 F 键回正适配
        elif key == Qt.Key_F:
            self.reset_view_front_fit()

        self.update()

    def mousePressEvent(self, event):
        self._last_pos = event.pos()
        if event.button() == Qt.MiddleButton:
            # 中键：回正并自适应显示
            self.reset_view_front_fit()

    # def mouseMoveEvent(self, event):
    #     if not (event.buttons() & (Qt.LeftButton | Qt.RightButton)):
    #         return
    #     delta = event.pos() - self._last_pos
    #     self._last_pos = event.pos()

    #     if event.buttons() & Qt.LeftButton:
    #         # 左键：旋转
    #         sensitivity = 0.2
    #         self.camera.processMouseMovement(delta.x() * sensitivity, -delta.y() * sensitivity)
    #         self.update()
    #     elif event.buttons() & Qt.RightButton:
    #         # 右键：二维平移
    #         self.camera.pan_by_pixels(delta.x(), delta.y(), self.height(), self.camera.Zoom)
    #         self.update()

    # 20250816修改
    def mouseMoveEvent(self, event):
        if not (event.buttons() & (Qt.LeftButton | Qt.RightButton)):
            return
        delta = event.pos() - self._last_pos
        self._last_pos = event.pos()

        if event.buttons() & Qt.LeftButton:
            # 左键：绕中心轨道旋转（保持轨道半径不变）
            sensitivity = 0.2
            self.camera.processMouseMovement(delta.x() * sensitivity, -delta.y() * sensitivity)
            f = self.camera.Front
            self.camera.Position = QVector3D(-f.x() * self._orbit_distance,
                                             -f.y() * self._orbit_distance,
                                             -f.z() * self._orbit_distance)
            self.update()
        # elif event.buttons() & Qt.RightButton:
        #     # 右键：二维平移（移动模型，不移动相机）
        #     h = max(1, self.height())
        #     vfov_rad = float(np.deg2rad(self.camera.Zoom))
        #     world_per_pixel = 2.0 * self._orbit_distance * np.tan(max(1e-6, vfov_rad / 2.0)) / float(h)
        #     move_x = -float(delta.x()) * world_per_pixel
        #     move_y =  float(delta.y()) * world_per_pixel
        #     # 沿相机 Right/Up 的世界方向平移
        #     r = self.camera.Right
        #     u = self.camera.Up
        #     self._model_offset += (r * move_x + u * move_y)
        #     self._update_model_matrix()
        #     self.update()

        elif event.buttons() & Qt.RightButton:
            # 右键：二维平移（屏幕空间，像2D图片拖拽）
            w = max(1, self.width())
            h = max(1, self.height())
            self._pan_ndc[0] +=  2.0 * float(delta.x()) / float(w)
            self._pan_ndc[1] += -2.0 * float(delta.y()) / float(h)
            self.update()

    def wheelEvent(self, event):
        steps = event.angleDelta().y() / 120.0
        self.camera.processMouseScroll(steps)
        # 更新投影
        self._projection.setToIdentity()
        wh = self.size()
        aspect = max(1.0, float(wh.width()) / float(max(1, wh.height())))
        self._projection.perspective(self.camera.Zoom, aspect, self._near, self._far)
        self.update()

    # ---------- 内部 ----------
    # def _upload_gpu(self):
    #     """上传当前 CPU 点云到 GPU，需在上下文 current 下调用"""
    #     if self._point_count == 0 or self._vbo is None:
    #         # 清空缓冲
    #         glBindBuffer(GL_ARRAY_BUFFER, self._vbo)
    #         empty = np.empty((0,), dtype=np.float32)
    #         glBufferData(GL_ARRAY_BUFFER, empty.nbytes, empty, GL_STATIC_DRAW)
    #         return

    #     interleaved = np.hstack([self._points, self._colors]).astype(np.float32, copy=False)
    #     glBindBuffer(GL_ARRAY_BUFFER, self._vbo)
    #     glBufferData(GL_ARRAY_BUFFER, interleaved.nbytes, interleaved, GL_STATIC_DRAW)
    # 修复 _upload_gpu
    def _upload_gpu(self):
        """上传当前 CPU 点云到 GPU，需在上下文 current 下调用"""
        if self._vbo is None:
            return
        if self._point_count == 0:
            # 清空缓冲
            glBindBuffer(GL_ARRAY_BUFFER, self._vbo)
            empty = np.empty((0,), dtype=np.float32)
            glBufferData(GL_ARRAY_BUFFER, empty.nbytes, empty, GL_STATIC_DRAW)
            return

        interleaved = np.hstack([self._points, self._colors]).astype(np.float32, copy=False)
        glBindBuffer(GL_ARRAY_BUFFER, self._vbo)
        glBufferData(GL_ARRAY_BUFFER, interleaved.nbytes, interleaved, GL_STATIC_DRAW)