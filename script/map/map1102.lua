local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -3.15
MapInfo.Camera.Z0 = -3.3
MapInfo.Camera.X1 = 3.15
MapInfo.Camera.Z1 = 3.1
if CheckGameFlag(1934) == true and CheckGameFlag(1100) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -3,
    Y0 = -2,
    Z0 = -3.2,
    X1 = 3,
    Y1 = 2,
    Z1 = -3.4,
    Action = 0,
    MapType = 11,
    MapNo = 3,
    PosNo = 2
  }
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -3,
    Y0 = -2,
    Z0 = -3.2,
    X1 = 3,
    Y1 = 2,
    Z1 = -3.4,
    Action = 0,
    MapType = 11,
    MapNo = 2,
    PosNo = 2
  }
end
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = 3.2,
  X1 = 3,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 11,
  MapNo = 2,
  PosNo = 1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.2,
  Y0 = -2,
  Z0 = -3,
  X1 = -3.4,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 11,
  MapNo = 10,
  PosNo = 4
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.2,
  Y0 = -2,
  Z0 = -3,
  X1 = 3.4,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 11,
  MapNo = 10,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = -3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -11.4673,
  Y = 0.0078,
  Z = 11.3404
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.0171,
  Y = 0.0078,
  Z = -12.4895
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 14
}
MapInfo.PosNum = local1
SetFieldBgmNo(5)
