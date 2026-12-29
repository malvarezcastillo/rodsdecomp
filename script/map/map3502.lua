local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4
MapInfo.Camera.Z0 = -4.9
MapInfo.Camera.X1 = 3.15
MapInfo.Camera.Z1 = 3.1
if GetGameProgress() >= 414 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -6,
    Y0 = -2.5,
    Z0 = -4.7,
    X1 = -0.5,
    Y1 = 2,
    Z1 = -4.9,
    Action = 0,
    MapType = 35,
    MapNo = 8,
    PosNo = -1
  }
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -6,
    Y0 = -2.5,
    Z0 = -4.7,
    X1 = -0.5,
    Y1 = 2,
    Z1 = -4.9,
    Action = 0,
    MapType = 35,
    MapNo = 1,
    PosNo = -1
  }
end
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.4,
  Y0 = -2.5,
  Z0 = 0,
  X1 = 3.2,
  Y1 = 2,
  Z1 = -2,
  Action = 0,
  MapType = 35,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2.5,
  Z0 = 3.2,
  X1 = -1,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 35,
  MapNo = 6,
  PosNo = -1
}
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
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -1.2263,
  Y = 0.0078,
  Z = -1.8855
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.5684,
  Y = 0.0078,
  Z = -0.2876
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.8416,
  Y = 0.0078,
  Z = -0.9456
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.3694,
  Y = 0.0078,
  Z = 1.0759
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
if GetGameProgress() >= 415 then
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
end
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 5
SetFieldBgmNo(4)
