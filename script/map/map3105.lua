local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
if CheckGameFlag(320) == true then
  MapInfo.Camera.X0 = 3.95
  MapInfo.Camera.Z0 = -3.9
  MapInfo.Camera.X1 = 10
  MapInfo.Camera.Z1 = 4
else
  MapInfo.Camera.X0 = 3.95
  MapInfo.Camera.Z0 = -4.3
  MapInfo.Camera.X1 = 10
  MapInfo.Camera.Z1 = 4
end
if CheckGameFlag(320) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = 7,
    Y0 = -2,
    Z0 = -3.8,
    X1 = 9,
    Y1 = 4,
    Z1 = -4,
    Action = 0,
    MapType = 31,
    MapNo = 2,
    PosNo = -1
  }
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = 7,
    Y0 = -2,
    Z0 = -4.1,
    X1 = 9,
    Y1 = 4,
    Z1 = -4.3,
    Action = 0,
    MapType = 31,
    MapNo = 2,
    PosNo = -1
  }
end
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.9,
  Y0 = -2,
  Z0 = -2,
  X1 = 3.6999999999999997,
  Y1 = 4,
  Z1 = 0,
  Action = 0,
  MapType = 31,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7,
  Y0 = -2,
  Z0 = 4.1,
  X1 = 9,
  Y1 = 4,
  Z1 = 4.3,
  Action = 0,
  MapType = 31,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 5.3,
  Y = 0.0078,
  Z = -1.6,
  Radius = 0.6,
  Action = 2,
  Script = "/script/event/evt_0909.lbn",
  GameProgL = -1,
  GameProgH = 1000,
  EnableFlag = 318,
  DisableFlag = 323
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
if CheckGameFlag(318) == false then
  RegistFieldStartScript("/script/event/evt_0907.lbn")
end
if CheckGameFlag(320) == true then
  RegistFieldStartScript("/script/event/gla_evt_001.lbn")
end
SetFieldBgmNo(7)
