import PyMps as m_ps
import PyMpCv as mcv
import Py_MpCv as m_cv
import PyMpMeasure as mpme
import Py_MpMeasure as m_pme
import ctypes as ct


filepath1 = r"E:\temp\0A8C-2634-0009-0219-Dump260225163241\6.mpdat"
filepath2 = r"E:\temp\0A8C-2634-0009-0219-Dump260225163241\7.mpdat"


# 定义两个ROI区域：芯片上的特定检测区域
roiinfos = [
    None,
    [
        None,
        [
            [1, 100, 150, 200, 180],   # ROI 1: 从(100,150)开始，宽200，高180
            [2, 400, 300, 150, 150],   # ROI 2: 从(400,300)开始，宽150，高150
        ]
    ]
]


def main_local_load(path):
    data, color_range = m_ps.Uitls_LoadLoaclMpdata(path.encode('utf-8'))
    return data, color_range

def point_cloud_egs():
    data1, color_range1 = main_local_load(filepath1)
    # nppc1 = m_pme.Nppc_PointCloud_Create(data1)
    data2, color_range2 = main_local_load(filepath1)
    # nppc2 = m_pme.Nppc_PointCloud_Create(data2)

    reg_p2l, c3 = m_pme.Regs_GetRegistraionResult(data1, data2, 10, -10, roiinfos,debug=True)
    # mpme.Regs_GetRegistrationResult(data1, data2, 10, -10, roiinfos,debug=True)

    print(reg_p2l, c3)


if __name__ == '__main__':
    # m_cv.show_nppc(nppc1)
    point_cloud_egs()

