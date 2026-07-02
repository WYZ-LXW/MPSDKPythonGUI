import time
import os
import xml.dom.minidom

def GetTime():
    timepath_YMDHMS=time.strftime('%Y_%m_%d_%H_%M_%S',time.localtime(time.time()))
    timepath_YMDHM=time.strftime('%Y_%m_%d_%H_%M',time.localtime(time.time()))
    timepath_YMDH=time.strftime('%Y_%m_%d_%H',time.localtime(time.time()))
    timepath_YMD=time.strftime('%Y_%m_%d',time.localtime(time.time()))
    timepath_YM=time.strftime('%Y_%m',time.localtime(time.time()))
    return [timepath_YMDHMS,timepath_YMDHM,timepath_YMDH,timepath_YMD,timepath_YM]
spliter='_'
def GetSavePath(basepath=str,timepathid=int,operater=str,sensorid=str,posid=str,filetype=str):
    return basepath+GetTime()[timepathid]+spliter+operater+spliter+sensorid+spliter+posid+spliter+filetype

def ReadOpencvStorage(path):
    """打开一个Opencv保存的xml，读取其矩阵信息

    Args:
        path (_type_): 文件路径

    Returns:
        _type_: 3*4 RT矩阵
    """
    dom= xml.dom.minidom.parse(path)
    root = dom.documentElement
    mats= root.getElementsByTagName('Camera1ToCamera2TransformMatrix3D3x4')
    datanode=mats[0].getElementsByTagName('data')[0]
    datastr= str(datanode.childNodes[0].data).split('\n')
    rtv=[[0.,0.,0.,0.],[0.,0.,0.,0.],[0.,0.,0.,0.]]
    for y in range(1,4):
        dl= datastr[y].split(' ')
        for x in range(4,8):
            nump= dl[x].split('e')
            value=float(nump[0])*(10**float(nump[1]))
            rtv[y-1][x-4]=value
    return rtv
def ReadMpMeasureFile(path):
    """读取Mp测量文档

    Args:
        path (_type_): 文件路径

    Returns:
        _type_: 返回ROI信息
    """
    dom= xml.dom.minidom.parse(path)
    root = dom.documentElement
    models= root.getElementsByTagName('Model')
    roiinfo=[]
    lineroiinfo=[]
    rectroiinfo=[]
    for model in models:
        calssname= model.getAttribute('ClassName')
        if calssname=='MPMeasure.Framework.RectangleRegion':
            name_value= model.getElementsByTagName('Name')[0].getAttribute("Value")
            name_value= model.getElementsByTagName('Name')[0].getAttribute("Value")
            xstart= model.getElementsByTagName('XStartRelative')[0].getAttribute("Value")
            ystart= model.getElementsByTagName('YStartRelative')[0].getAttribute("Value")
            width= model.getElementsByTagName('Width')[0].getAttribute("Value")
            height= model.getElementsByTagName('Height')[0].getAttribute("Value")
            zstart= model.getElementsByTagName('ZStart')[0].getAttribute("Value")
            zend= model.getElementsByTagName('ZEnd')[0].getAttribute("Value")
            n= [int(s) for s in str.split(name_value) if s.isdigit()]
            rectroiinfo.append([n[0],int(xstart),int(ystart),int(width),int(height),float(zstart),float(zend)])
            #print(name_value,xtart,ytart,width,height)
        if calssname=='MPMeasure.Framework.EdgeRectangleRegion':
            name_value= model.getElementsByTagName('Name')[0].getAttribute("Value")
            xstart= model.getElementsByTagName('XStartRelative')[0].getAttribute("Value")
            ystart= model.getElementsByTagName('YStartRelative')[0].getAttribute("Value")
            width= model.getElementsByTagName('Width')[0].getAttribute("Value")
            height= model.getElementsByTagName('Height')[0].getAttribute("Value")
            zstart= model.getElementsByTagName('ZStart')[0].getAttribute("Value")
            zend= model.getElementsByTagName('ZEnd')[0].getAttribute("Value")
            n= [int(s) for s in str.split(name_value) if s.isdigit()]
            lineroiinfo.append([n[0],int(xstart),int(ystart),int(width),int(height),float(zstart),float(zend)])
            #print(name_value,xstart,ystart,width,height)
    roiinfo.append(['lineroi',lineroiinfo])#测量中的线区域[id,x0,y0,w,h]
    roiinfo.append(['rectroi',rectroiinfo])#测量中的点区域[id,x0,y0,w,h,zs,ze]
    return roiinfo