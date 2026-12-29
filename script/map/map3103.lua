local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
if CheckGameFlag(319) == true then
  MapInfo.Camera.X0 = -10
  MapInfo.Camera.Z0 = -1.8
  MapInfo.Camera.X1 = -3.95
  MapInfo.Camera.Z1 = 4.3
else
  MapInfo.Camera.X0 = -10
  MapInfo.Camera.Z0 = -2.3
  MapInfo.Camera.X1 = -3.95
  MapInfo.Camera.Z1 = 4.3
end
if CheckGameFlag(319) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -9,
    Y0 = -2,
    Z0 = -1.7,
    X1 = -7,
    Y1 = 4,
    Z1 = -1.9,
    Action = 0,
    MapType = 31,
    MapNo = 0,
    PosNo = -1
  }
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -9,
    Y0 = -2,
    Z0 = -2,
    X1 = -7,
    Y1 = 4,
    Z1 = -2.2,
    Action = 0,
    MapType = 31,
    MapNo = 0,
    PosNo = -1
  }
end
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.9,
  Y0 = -2,
  Z0 = 0,
  X1 = -3.6999999999999997,
  Y1 = 4,
  Z1 = 2,
  Action = 0,
  MapType = 31,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = -2,
  Z0 = 4.4,
  X1 = -5,
  Y1 = 4,
  Z1 = 4.6000000000000005,
  Action = 0,
  MapType = 31,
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(185) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3103.lbn",
    X = -4.7085,
    Y = 0.0078,
    Z = -1.4368
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -7.997559,
  Y = 0.0078,
  Z = -1.118408
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.02612,
  Y = 0.0078,
  Z = 1.20263
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.06933,
  Y = 0.0078,
  Z = -0.63354
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 47}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
if CheckGameFlag(319) == true then
  RegistFieldStartScript("/script/event/gla_evt_001.lbn")
end
SetFieldBgmNo(7)
