from enum import Enum
import numpy as np
from PyQt5.QtGui import QVector3D, QMatrix4x4
import math
from pointcloud_utils import compute_bounds, compute_fit_distance, compute_depth_range


class CameraMovement(Enum):
    """
    Enum representing different types of cameras.
    """
    FORWARD = 0,
    BACKWARD = 1,
    LEFT = 2,
    RIGHT = 3


# 默认值
YAW = -90.0
PITCH = 0.0
SPEED = 0.01
SENSITIVITY = 1.0
ZOOM = 45.0


class Camera:
    def __init__(self, position=None, up=None, yaw=YAW, pitch=PITCH):
        if position is None:
            position = QVector3D(0.0, 0.0, 0.0)
        if up is None:
            up = QVector3D(0.0, 1.0, 0.0)

        self.Position = position
        self.WorldUp = up
        # self.Front = QVector3D(0.0, 0.0, -1.0)
        self.Front = QVector3D(0.0, 0.0, 0.0)
        self.Up = QVector3D()
        self.Right = QVector3D()

        self.Yaw = yaw
        self.Pitch = pitch

        self.MovementSpeed = SPEED
        self.mouseSensitivity = SENSITIVITY
        self.Zoom = ZOOM

        self.updateCameraVectors()

    # Alternative constructor with scalar values
    @classmethod
    def from_scalars(cls, pos_x, pos_y, pos_z, up_x, up_y, up_z, yaw, pitch):
        position = QVector3D(pos_x, pos_y, pos_z)
        up = QVector3D(up_x, up_y, up_z)
        return cls(position, up, yaw, pitch)

    def getViewMatrix(self) -> QMatrix4x4:
        """
        Returns the view matrix for the camera.
        """
        view_matrix = QMatrix4x4()
        view_matrix.lookAt(self.Position, self.Position + self.Front, self.Up)
        return view_matrix

    def processKeyBoard(self,direction: CameraMovement, deltaTime: float) -> object:
        velocity = self.MovementSpeed * deltaTime
        if direction == CameraMovement.FORWARD:
            self.Position += self.Front * velocity
        elif direction == CameraMovement.BACKWARD:
            self.Position -= self.Front * velocity
        elif direction == CameraMovement.LEFT:
            self.Position -= self.Right * velocity
        elif direction == CameraMovement.RIGHT:
            self.Position += self.Right * velocity

    def processMouseMovement(self, xoffset: float, yoffset: float, constrainPitch: bool = True):
        xoffset *= self.mouseSensitivity
        yoffset *= self.mouseSensitivity

        self.Yaw += xoffset
        self.Pitch += yoffset

        # if constrainPitch:
        #     if self.Pitch >89.0:
        #         self.Pitch = 89.0
        #     if self.Pitch < -89.0:
        #         self.Pitch = -89.0
        self.updateCameraVectors()

    def processMouseScroll(self, yoffset: float):
        self.Zoom -= yoffset
        if self.Zoom < 1.0:
            self.Zoom = 1.0
        if self.Zoom > 45.0:
            self.Zoom = 45.0

    def updateCameraVectors(self) -> object:
        front = QVector3D()
        front.setX(math.cos(math.radians(self.Yaw)) * math.cos(self.Pitch*math.pi/180.0))
        front.setY(math.sin(math.radians(self.Pitch)))
        front.setZ(math.sin(math.radians(self.Yaw)) * math.cos(math.radians(self.Pitch)))
        front.normalize()
        self.Front = front
        self.Right = QVector3D.crossProduct(self.Front, self.WorldUp)
        self.Right.normalize()
        self.Up = QVector3D.crossProduct(self.Right, self.Front)
        self.Up.normalize()

    def reset_front(self):
        """重置为正视视角（沿 -Z 观察）"""
        self.Yaw = -90.0
        self.Pitch = 0.0
        self.updateCameraVectors()

    def pan_by_pixels(self, dx_pixels: float, dy_pixels: float,
                      viewport_height: int, vfov_deg: float):
        """
        屏幕像素位移 -> 相机沿自身 Right/Up 的平移（二维平移）。
        依赖相机到原点的距离估算屏幕像素到世界单位的比例。
        """
        if viewport_height <= 0:
            return
        # 估算与原点距离（与 reset_view_front_fit 配合：模型中心搬到原点）
        px, py, pz = self.Position.x(), self.Position.y(), self.Position.z()
        dist = math.sqrt(px*px + py*py + pz*pz)
        vfov_rad = math.radians(max(1e-3, vfov_deg))
        world_per_pixel = 2.0 * dist * math.tan(vfov_rad * 0.5) / float(viewport_height)

        move_x = -dx_pixels * world_per_pixel
        move_y =  dy_pixels * world_per_pixel

        self.Position -= self.Right * move_x
        self.Position -= self.Up * move_y

