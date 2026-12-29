local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -2.15
MapInfo.Camera.Z0 = 7
MapInfo.Camera.X1 = 1
MapInfo.Camera.Z1 = 13
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.2,
  Y0 = -2,
  Z0 = 7,
  X1 = -2.4,
  Y1 = 2,
  Z1 = 13,
  Action = 0,
  MapType = 27,
  MapNo = 5,
  PosNo = -1
}
if CheckGameFlag(1599) == true or CheckGameFlag(1600) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -0.6,
    Y = 0.5078,
    Z = 8.4,
    Radius = 0.2,
    Action = 1,
    MapType = 77,
    MapNo = 24,
    PosNo = 4
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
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
  X = 13,
  Y = 0.0078,
  Z = 12.8
}
MapInfo.PosNum = local1
SetFieldBgmNo(8)
