import time
import numpy as np
import pyqtgraph.opengl as gl
from PyQt5 import QtWidgets
from pyqtgraph import ColorMap
from MainWindowUI import Ui_MainWindow
from PyQt5.QtWidgets import QMainWindow, QApplication, QMessageBox
from PyQt5.QtCore import Qt
import sys
import ctypes as ct
from Camera_Factory import Mpscameramanager, Mpscameraworker, state_callback, log_callback, mpme
# from MPGLViewWidget import CustomGLViewWidget


from mp_sdk_openglwidget import MPPointCloudGLWidget
from PyMps import Mpscamera
import PyMps as mps
from RewriteUIFunction import CollapsibleBox,WorkModeGroupBox,BinnningGroupBox

from pointcloud_visualizer import PointCloudVisualizer


# 指针变量[0]的作用是：把 “内存地址”（指针）转换成 “地址指向的结构体实例”， 指针.contents = 和 指针[0] 等价

# 20260702第二次测试


def create_colormap(self, z_values):
    """创建颜色映射：纯红→纯紫，范围归一化到当前可见 z[min,max]"""
    from colormap_utils import red_purple_colormap
    z_min = float(np.min(z_values))
    z_max = float(np.max(z_values))
    colors = red_purple_colormap(z_values, z_min=z_min, z_max=z_max, reverse=False)
    return colors  # (N,3) float32 in [0,1]


class MainWindow(QMainWindow):
    def __init__(self, parent=None):
        super(QMainWindow,self).__init__(parent)

        self.ui = Ui_MainWindow()
        self.ui.setupUi(self)

        # enable_toolbox_toggle(self.ui.toolBox)

        # 初始化相机管理器
        self.camera_manager = None
        self.camera = None

        self.mpsCameraInfo = None

        """
        # 替换原来的 openGLWidget
        self.gl_widget = CustomGLViewWidget()
        self.ui.openGLWidget = self.gl_widget
        self.ui.verticalLayout.replaceWidget(self.ui.openGLWidget, self.gl_widget)
        """

        # # 替换原来的 openGLWidget
        # # self.gl_widget = PointCloudGLWidget()
        # self.gl_widget = PointCloudWidget()
        # self.gl_widget.setFocusPolicy(Qt.StrongFocus)
        # self.gl_widget.setMouseTracking(True)
        # # 移除原来的 openGLWidget
        # self.ui.horizontalLayout_4.removeWidget(self.ui.openGLWidget)
        # self.ui.openGLWidget.deleteLater()
        # # 添加新的 GLViewWidget
        # self.ui.horizontalLayout_4.addWidget(self.gl_widget)

        # 替换原来的 openGLWidget
        self.gl_widget = MPPointCloudGLWidget()
        self.gl_widget.setFocusPolicy(Qt.StrongFocus)
        self.gl_widget.setMouseTracking(True)
        self.ui.verticalLayout_2.removeWidget(self.ui.openGLWidget)
        self.ui.openGLWidget.deleteLater()
        self.ui.verticalLayout_2.addWidget(self.gl_widget)


        # # 1) 在现有滚动区/左侧面板处替换 toolbox
        parent_layout = self.ui.verticalLayout_4  # 这是 MainWindowUI.py 中 toolBox 所在的布局
        # if self.ui.toolBox is not None:
        #     parent_layout.removeWidget(self.ui.toolBox)
        #     self.ui.toolBox.deleteLater()
        #     self.ui.toolBox = None

        # 2) 添加一个 CollapsibleBox
        box = CollapsibleBox("基本")                                  # 基本设置折叠面板
        parent_layout.addWidget(box)
        # # 3) 给 CollapsibleBox 设置内容布局（先占位，后续你把 groupbox、radiobuttons 等加进去）
        # content_layout = QtWidgets.QVBoxLayout()
        # content_layout.setContentsMargins(6, 6, 6, 6)
        # content_layout.setSpacing(9)
        # # content_layout.addWidget(your_groupbox)  # 之后你在这里添加 groupbox 和 radiobuttons
        # content_layout.addStretch()
        # box.setContentLayout(content_layout)

        # 创建 groupbox 并放入折叠面板内容                 # 工作模式groupbox
        group = WorkModeGroupBox()
        content_layout = QtWidgets.QVBoxLayout()
        content_layout.setContentsMargins(6, 6, 6, 6)
        content_layout.setSpacing(9)
        content_layout.addWidget(group)

        # BINNING模式groupbox
        self.bincombox_group = BinnningGroupBox()
        content_layout.addWidget(self.bincombox_group)

        content_layout.addStretch()
        box.setContentLayout(content_layout)




        parent_layout.addStretch()

        # 取回 8 个单选按钮，便于绑定信号
        self.radio_buttons = group.buttons()

        # 初始化点云可视化器
        # self.visualizer = PointCloudVisualizer(self.ui.openGLWidget)
        self.visualizer = PointCloudVisualizer(self.gl_widget)

        # 连接信号槽
        self.signalconnect()

        # 状态标志
        self.camera_connected = False

    def signalconnect(self):
        # self.ui.pushButton.clicked.connect(self.acquire_point_cloud)
        """连接UI信号与槽函数"""
        self.ui.pushButton.clicked.connect(self.toggle_camera_connection)
        self.ui.pushButton_2.clicked.connect(self.capture_point_cloud)
        self.ui.pushButton_3.clicked.connect(self.clear_visualization)
        self.ui.pushButton_4.clicked.connect(self.savePointCloud)
        # radio_buttons = [
        #     self.ui.radioButton,
        #     self.ui.radioButton_2,
        #     self.ui.radioButton_3,
        #     self.ui.radioButton_4,
        #     self.ui.radioButton_5,
        #     self.ui.radioButton_6,
        #     self.ui.radioButton_7,
        #     self.ui.radioButton_8,
        # ]
        # for idx, btn in enumerate(radio_buttons):
        for idx, btn in enumerate(self.radio_buttons):
            btn.clicked.connect(lambda checked, i=idx: self.on_workmode_changed(i, checked))

        self.bincombox_group.bin_checkbox.stateChanged.connect(
            lambda state: self.setBinningState(state == Qt.Checked))

    def toggle_camera_connection(self):
        """连接/断开相机"""
        if self.camera_connected:
            self.disconnect_camera()
            self.ui.pushButton.setText("连接相机")
        else:
            if self.connect_camera():
                self.ui.pushButton.setText("断开连接")
                self.ui.pushButton_2.setEnabled(True)
            else:
                self.show_error_message("无法连接相机", "请检查相机是否已正确连接")

    def connect_camera(self):
        """连接相机"""
        try:
            if self.camera is not None:
                self.disconnect_camera()

            # 初始化相机管理器
            self.camera_manager = Mpscameramanager()
            self.camera_manager.Find_Employer()

            if not self.camera_manager.EmployerList:
                self.show_error_message("未找到相机", "请确保相机已正确连接")
                return False

            # 创建相机工作器
            self.camera = Mpscameraworker(
                self.camera_manager.EmployerList[0],
                state_callback,
                log_callback
            )

            # 打开相机
            self.camera.Employed()
            time.sleep(0.5)  # 给相机一点初始化时间

            if not self.camera.is_connected():
                self.show_error_message("相机连接失败", "无法与相机建立连接")
                return False

            self.camera_connected = True
            print("相机已成功连接")

            work_mode = self.getCameraInfo()
            self.getWorkModeFromDevice(work_mode)

            self.getBinnginState()

            return True


        except Exception as e:
            print(f"连接相机时出错: {str(e)}")
            self.show_error_message("相机连接错误", str(e))
            return False

    def disconnect_camera(self):
        """断开相机连接"""
        try:
            if self.camera is not None:
                self.camera.Fired()
                # del self.camera
                self.camera = None
            if self.camera_manager is not None:
                # del self.camera_manager
                self.camera_manager = None
            self.camera_connected = False
            print("相机已断开连接")
        except Exception as e:
            print(f"断开相机连接时出错: {str(e)}")

    def capture_point_cloud(self):
        """采集点云数据"""
        if not self.camera_connected or self.camera is None:
            self.show_error_message("相机未连接", "请先连接相机")
            return
        try:

            # 发送采集指令
            self.camera.TakeImage()
            print("已发送采集指令，等待数据...")

            # 等待数据
            if not self.camera.wait_for_data():
                self.show_error_message("采集超时", "未能在指定时间内获取点云数据")
                return

            # 获取并显示点云
            nppc = mpme.Nppc_Create(ct.pointer(self.camera.lastwork))
            if not self.visualizer.update_visualization(nppc):
                self.show_error_message("无效数据", "未能获取有效点云数据")

        except Exception as e:
            print(f"采集点云时出错: {str(e)}")
            self.show_error_message("采集错误", str(e))

    def clear_visualization(self):
        """清除可视化"""
        self.visualizer.clear_visualization()

    def savePointCloud(self):
        # 保存数据
        colormax = 10.0
        colormin = -10.0
        save_path = b"output224.mpdat"
        mpme.mps.Utils_SaveLocalMpdat(self.camera.lastwork, save_path, colormax, colormin)
        print("数据已保存到 output224.mpdat")

    def show_error_message(self, title, message):
        """显示错误消息"""
        msg = QMessageBox()
        msg.setIcon(QMessageBox.Critical)
        msg.setText(message)
        msg.setWindowTitle(title)
        msg.exec_()

    def closeEvent(self, event):
        """窗口关闭事件处理"""
        if self.camera_connected:
            self.disconnect_camera()
        event.accept()

    def getCameraInfo(self):            # 目前这里只是获取了工作模式，后续考虑添加单独的工作模式获取
        """获取相机信息"""
        self.mpsCameraInfo = Mpscamera()
        self.mpsCameraInfo.GetCameraInfoFromDevice(self.camera.worker)
        work_mode = self.mpsCameraInfo.basicsettings['WorkingMode']
        return work_mode

    def getWorkModeFromDevice(self, work_mode):
        """获取相机工作模式"""
        mode_enum = mps.MPSizectorS_WorkingModeTypeEnum[work_mode]
        print(f"当前工作模式: {mode_enum.name}")
        mode_index = mode_enum.value  # 假设枚举值与RadioButton顺序一致
        # radio_buttons = [
        #     self.ui.radioButton,
        #     self.ui.radioButton_2,
        #     self.ui.radioButton_3,
        #     self.ui.radioButton_4,
        #     self.ui.radioButton_5,
        #     self.ui.radioButton_6,
        #     self.ui.radioButton_7,
        #     self.ui.radioButton_8,
        # ]
        # for i, btn in enumerate(radio_buttons):
        for i, btn in enumerate(self.radio_buttons):
            btn.setChecked(i == mode_index)

    def on_workmode_changed(self, index, checked):
        """处理工作模式切换"""
        if checked and self.camera_connected and self.camera is not None:
            # 获取枚举类型
            workmode_enum = list(mps.MPSizectorS_WorkingModeTypeEnum)[index]
            print(f"切换工作模式: {workmode_enum.name}")
            print("index ",index)
            mps.SensorSetWorkingMode(self.camera.worker, workmode_enum.value)
            print(f"工作模式已切换到: {workmode_enum.name}")


    def getBinnginState(self):
        """获取Binning状态"""
        if self.camera_connected and self.camera is not None:
            binning_enabled = mps.SensorGetBinningState(self.camera.worker)
            print(f"Binning状态: {'启用' if binning_enabled else '禁用'}")
            if binning_enabled:
                self.bincombox_group.bin_checkbox.setChecked(True)
            return binning_enabled
        return False

    def setBinningState(self, enable):
        """设置Binning状态"""
        if self.camera_connected and self.camera is not None:
            mps.SensorSetBinningState(self.camera.worker, enable)
            print(f"Binning状态已{'启用' if enable else '禁用'}")
            self.bincombox_group.bin_checkbox.setChecked(enable)
        else:
            print("相机未连接，无法设置Binning状态")


if __name__ == '__main__':
    app = QApplication(sys.argv)
    win = MainWindow()
    win.show()
    sys.exit(app.exec_())