local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -10
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = -3
MapInfo.Camera.Z1 = -5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9,
  Y0 = -2,
  Z0 = -4.9,
  X1 = -3,
  Y1 = 2,
  Z1 = -4.7,
  Action = 0,
  MapType = 30,
  MapNo = 3,
  PosNo = -1
}
if CheckGameFlag(321) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -7.5,
    Y = -0.0522,
    Z = -10,
    Radius = 0.2,
    Action = 1,
    MapType = 32,
    MapNo = 0,
    PosNo = 1
  }
end
if GetGameProgress() == 901 and CheckGameFlag(321) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -5.5,
    Y0 = -2,
    Z0 = -9,
    X1 = -4.5,
    Y1 = 2,
    Z1 = -8.8,
    Action = 2,
    Script = "/script/event/evt_0915.lbn",
    GameProgL = 901,
    GameProgH = 901,
    EnableFlag = -1,
    DisableFlag = 56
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
  X = -3.5,
  Y = 0.0078,
  Z = -8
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
  X = -5.2021,
  Y = 0.0078,
  Z = -9.906
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.022,
  Y = 0.0078,
  Z = -6.6162
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 47}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)
