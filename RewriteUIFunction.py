from PyQt5 import QtCore, QtWidgets
from PyQt5.QtWidgets import QSizePolicy


class CollapsibleBox(QtWidgets.QWidget):
    """
    可嵌入任意布局的折叠面板。

    特性：
    - 头部使用 QToolButton，带方向箭头
    - 内容区域放在 QScrollArea 内，支持内容超出时滚动
    - 支持展开/折叠动画

    典型用法：
        box = CollapsibleBox("基本设置")
        layout = QtWidgets.QVBoxLayout()
        # 在 layout 中添加你的控件...
        box.setContentLayout(layout)
        someParentLayout.addWidget(box)
    """

    toggled = QtCore.pyqtSignal(bool)

    def __init__(
        self,
        title: str = "",
        parent: QtWidgets.QWidget = None,
        *,
        start_collapsed: bool = True,
        animate: bool = True,
        duration_ms: int = 250,
    ) -> None:
        super().__init__(parent)

        self._animate = animate
        self._duration_ms = int(max(0, duration_ms))

        self._toggle_button = QtWidgets.QToolButton(text=title, checkable=True)
        self._toggle_button.setChecked(not start_collapsed)
        self._toggle_button.setStyleSheet("QToolButton { border: none; background-color: rgb(255, 255, 127);}")
        self._toggle_button.setSizePolicy(QSizePolicy.Preferred, QSizePolicy.Fixed)       # Preferred Expanding
        self._toggle_button.setToolButtonStyle(QtCore.Qt.ToolButtonTextBesideIcon)
        self._toggle_button.setArrowType(
            QtCore.Qt.DownArrow if not start_collapsed else QtCore.Qt.RightArrow
        )

        self._content_area = QtWidgets.QScrollArea()
        self._content_area.setFrameShape(QtWidgets.QFrame.NoFrame)
        self._content_area.setSizePolicy(
            QtWidgets.QSizePolicy.Expanding,
            QtWidgets.QSizePolicy.Fixed,
        )
        self._content_area.setMaximumHeight(0 if start_collapsed else 16777215)
        self._content_area.setMinimumHeight(0)
        self._content_widget = None  # type: QtWidgets.QWidget | None

        main_layout = QtWidgets.QVBoxLayout(self)
        main_layout.setSpacing(0)
        main_layout.setContentsMargins(0, 0, 0, 0)
        main_layout.addWidget(self._toggle_button)
        main_layout.addWidget(self._content_area)

        self._animation_group = QtCore.QParallelAnimationGroup(self)
        self._anim_min_h = QtCore.QPropertyAnimation(self, b"minimumHeight")
        self._anim_max_h = QtCore.QPropertyAnimation(self, b"maximumHeight")
        self._anim_content_h = QtCore.QPropertyAnimation(self._content_area, b"maximumHeight")
        for anim in (self._anim_min_h, self._anim_max_h, self._anim_content_h):
            anim.setDuration(self._duration_ms)
        self._animation_group.addAnimation(self._anim_min_h)
        self._animation_group.addAnimation(self._anim_max_h)
        self._animation_group.addAnimation(self._anim_content_h)

        self._toggle_button.toggled.connect(self._on_toggled)

    def setTitle(self, title: str) -> None:
        self._toggle_button.setText(title)

    def title(self) -> str:
        return self._toggle_button.text()

    def isExpanded(self) -> bool:
        return self._toggle_button.isChecked()

    def setExpanded(self, expanded: bool) -> None:
        if self._toggle_button.isChecked() == expanded:
            return
        self._toggle_button.setChecked(expanded)
        # _on_toggled 会被触发并驱动动画

    def setContentLayout(self, layout: QtWidgets.QLayout) -> None:
        if not isinstance(layout, QtWidgets.QLayout):
            raise TypeError("layout 必须是 QLayout 子类实例")

        if self._content_widget is None:
            self._content_widget = QtWidgets.QWidget(self._content_area)
            self._content_area.setWidget(self._content_widget)
            self._content_area.setWidgetResizable(True)

        if self._content_widget.layout() is not None:
            old_layout = self._content_widget.layout()
            # 将旧布局中的控件迁移到新布局，避免被销毁
            while old_layout.count():
                item = old_layout.takeAt(0)
                w = item.widget()
                if w is not None:
                    layout.addWidget(w)
            old_layout.setParent(None)

        self._content_widget.setLayout(layout)
        self._recalculate_animations()

    def setContentWidget(self, widget: QtWidgets.QWidget) -> None:
        container_layout = QtWidgets.QVBoxLayout()
        container_layout.setContentsMargins(0, 0, 0, 0)
        container_layout.addWidget(widget)
        container_layout.addStretch()
        self.setContentLayout(container_layout)

    def _on_toggled(self, checked: bool) -> None:
        self._toggle_button.setArrowType(QtCore.Qt.DownArrow if checked else QtCore.Qt.RightArrow)

        if not self._animate:
            self._content_area.setMaximumHeight(16777215 if checked else 0)
            self._content_area.setVisible(True)
            self.toggled.emit(checked)
            return

        if self._content_widget is None:
            self.toggled.emit(checked)
            return

        content_height = self._effective_content_height()
        collapsed_height = self.sizeHint().height() - self._content_area.maximumHeight()

        for anim in (self._anim_min_h, self._anim_max_h, self._anim_content_h):
            anim.setDuration(self._duration_ms)

        self._anim_min_h.setStartValue(collapsed_height)
        self._anim_min_h.setEndValue(collapsed_height + content_height)
        self._anim_max_h.setStartValue(collapsed_height)
        self._anim_max_h.setEndValue(collapsed_height + content_height)
        self._anim_content_h.setStartValue(0)
        self._anim_content_h.setEndValue(content_height)

        self._animation_group.setDirection(
            QtCore.QAbstractAnimation.Forward if checked else QtCore.QAbstractAnimation.Backward
        )
        self._animation_group.start()
        self.toggled.emit(checked)

    def _recalculate_animations(self) -> None:
        if self._content_widget is None:
            return
        content_height = self._effective_content_height()
        collapsed_height = self.sizeHint().height() - self._content_area.maximumHeight()
        self._anim_min_h.setStartValue(collapsed_height)
        self._anim_min_h.setEndValue(collapsed_height + content_height)
        self._anim_max_h.setStartValue(collapsed_height)
        self._anim_max_h.setEndValue(collapsed_height + content_height)
        self._anim_content_h.setStartValue(0)
        self._anim_content_h.setEndValue(content_height)

        if self.isExpanded():
            self._content_area.setMaximumHeight(content_height)
        else:
            self._content_area.setMaximumHeight(0)

    def _effective_content_height(self) -> int:
        if self._content_widget is None:
            return 0
        if self._content_widget.layout() is None:
            return 0
        return max(0, self._content_widget.layout().sizeHint().height())


class WorkModeGroupBox(QtWidgets.QGroupBox):
    def __init__(self, title="工作模式", parent=None):
        super().__init__(title, parent)

        grid = QtWidgets.QGridLayout()
        grid.setContentsMargins(6, 6, 6, 6)
        grid.setSpacing(9)
        self.setLayout(grid)

        self.label3d = QtWidgets.QLabel("3D", self)
        self.label3d.setMaximumSize(QtCore.QSize(16777215, 30))
        grid.addWidget(self.label3d, 0, 0, 1, 1)

        self.label2d = QtWidgets.QLabel("2D", self)
        self.label2d.setMaximumSize(QtCore.QSize(16777215, 30))
        grid.addWidget(self.label2d, 0, 1, 1, 1)

        self._radio_buttons = []

        # 左列（3D）4个
        for row in range(4):
            rb = QtWidgets.QRadioButton("RadioButton", self)
            rb.setMinimumSize(QtCore.QSize(0, 20))
            grid.addWidget(rb, row + 1, 0, 1, 1)
            self._radio_buttons.append(rb)

        # 右列（2D）4个
        for row in range(4):
            rb = QtWidgets.QRadioButton("RadioButton", self)
            rb.setMinimumSize(QtCore.QSize(0, 20))
            grid.addWidget(rb, row + 1, 1, 1, 1)
            self._radio_buttons.append(rb)

    def buttons(self):
        return self._radio_buttons

    def leftButtons(self):
        return self._radio_buttons[:4]

    def rightButtons(self):
        return self._radio_buttons[4:]


class BinnningGroupBox(QtWidgets.QGroupBox):
    def __init__(self,title="Binning", parent=None):
        super().__init__(title, parent)

        vlay = QtWidgets.QVBoxLayout()
        vlay.setContentsMargins(6,6,6,6)
        vlay.setSpacing(9)
        self.setLayout(vlay)

        self.bin_checkbox = QtWidgets.QCheckBox(self)
        self.bin_checkbox.setMinimumSize(QtCore.QSize(0,30))
        self.bin_checkbox.setText("Enable Binning")
        vlay.addWidget(self.bin_checkbox)


class ROIGroupBox(QtWidgets.QGroupBox):
    def __init__(self, title='ROI',parent=None):
        super().__init__(title,parent)

        vlay = QtWidgets.QVBoxLayout()
        vlay.setContentsMargins(6, 6, 6, 6)
        vlay.setSpacing(9)
        self.setLayout(vlay)

        hlay1 = QtWidgets.QHBoxLayout()
        hlay1.setContentsMargins(6, 6, 6, 6)
        hlay1.setSpacing(9)
        vlay.addLayout(hlay1)

        hlay2 = QtWidgets.QHBoxLayout()
        hlay2.setContentsMargins(6, 6, 6, 6)
        hlay2.setSpacing(9)
        vlay.addLayout(hlay2)

        hlay3 = QtWidgets.QHBoxLayout()
        hlay3.setContentsMargins(6, 6, 6, 6)
        hlay3.setSpacing(9)
        vlay.addLayout(hlay3)

        hlay4 = QtWidgets.QHBoxLayout()
        hlay4.setContentsMargins(6, 6, 6, 6)
        hlay4.setSpacing(9)
        vlay.addLayout(hlay4)

        self.x_label = QtWidgets.QLabel("X起始:", self)
        self.x_lineedit = QtWidgets.QLineEdit(self)
        # self.xHorSlider = QtWidgets.QSlider(QtCore.Qt.Horizontal, self)
        self.xHorSlider = QtWidgets.QHorizontalSlider(self)


