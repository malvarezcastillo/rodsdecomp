local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0,
  Z = -1.1442,
  Radius = 0.2,
  Action = 5,
  Script = "/script/event/multi_chatend.lbn"
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
SetFieldBgmNo(5)
