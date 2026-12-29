local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = -9
MapInfo.Camera.Z1 = -8.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.8,
  Y0 = -2,
  Z0 = -15,
  X1 = -8.6,
  Y1 = 2,
  Z1 = -9,
  Action = 0,
  MapType = 77,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = -8.8,
  X1 = -9,
  Y1 = 2,
  Z1 = -8.6,
  Action = 0,
  MapType = 77,
  MapNo = 5,
  PosNo = -1
}
if CheckGameFlag(1599) == true and CheckGameFlag(1604) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -12.4839,
    Y = 0,
    Z = -13.9282,
    Radius = 0.2,
    Action = 1,
    MapType = 76,
    MapNo = 0,
    PosNo = 4
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -9.318115,
  Y = 1.507812,
  Z = -6.51001
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.0371,
  Y = 0.0078,
  Z = 2.3829
}
MapInfo.PosNum = local1
if CheckGameFlag(1599) == true and CheckGameFlag(1604) == false then
  RegistFieldStartScript("/script/event/gla_evt_002.lbn")
end
SetFieldBgmNo(8)
