local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = -5.95
MapInfo.Camera.Z1 = -6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.9,
  Y0 = -2,
  Z0 = -12,
  X1 = -5.7,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 26,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = -5.9,
  X1 = -7,
  Y1 = 2,
  Z1 = -5.7,
  Action = 0,
  MapType = 26,
  MapNo = 4,
  PosNo = -1
}
if CheckGameFlag(551) == true and CheckGameFlag(553) == true and CheckGameFlag(554) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -11.0131,
    Y = 0.0078,
    Z = -8.9938,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub01/sub_0030f.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 553,
    DisableFlag = 554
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
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -10.9128,
  Y = 0.0078,
  Z = -11.1377
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.905,
  Y = 0.0078,
  Z = -11.2317
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.0068,
  Y = 0.0078,
  Z = -8.3179
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.4897,
  Y = 0.0078,
  Z = -6.83398
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(8)
