local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
if CheckGameFlag(318) == true then
  MapInfo.Camera.X0 = -12
  MapInfo.Camera.Z0 = 4.1
  MapInfo.Camera.X1 = -3.95
  MapInfo.Camera.Z1 = 10
else
  MapInfo.Camera.X0 = -12
  MapInfo.Camera.Z0 = 3.7
  MapInfo.Camera.X1 = -3.95
  MapInfo.Camera.Z1 = 10
end
if CheckGameFlag(318) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -7,
    Y0 = -2,
    Z0 = 4.2,
    X1 = -5,
    Y1 = 4,
    Z1 = 4,
    Action = 0,
    MapType = 31,
    MapNo = 3,
    PosNo = -1
  }
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -7,
    Y0 = -2,
    Z0 = 3.9,
    X1 = -5,
    Y1 = 4,
    Z1 = 3.6999999999999997,
    Action = 0,
    MapType = 31,
    MapNo = 3,
    PosNo = -1
  }
end
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.9,
  Y0 = -2,
  Z0 = 7,
  X1 = -3.6999999999999997,
  Y1 = 4,
  Z1 = 9,
  Action = 0,
  MapType = 31,
  MapNo = 7,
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -5.0227,
  Y = 0.0078,
  Z = 5.43774
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.229,
  Y = 0.0078,
  Z = 4.80249
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.0085,
  Y = 0.0078,
  Z = 7.31909
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.9136,
  Y = 0.0078,
  Z = 8.1372
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.6458,
  Y = 0.0078,
  Z = 8.6267
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 47}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
if CheckGameFlag(318) == true then
  RegistFieldStartScript("/script/event/gla_evt_001.lbn")
end
SetFieldBgmNo(7)
