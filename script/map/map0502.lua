local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -1.2,
  Y = 0,
  Z = -0.35,
  Radius = 0.2,
  Action = 0,
  MapType = 5,
  MapNo = 0,
  PosNo = 2
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -1,
  Y = 0,
  Z = -0.14999999999999997
}
MapInfo.PosNum = local1
SetFieldBgmNo(9)
