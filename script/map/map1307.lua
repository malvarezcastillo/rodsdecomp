local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.85
MapInfo.Camera.Z0 = -6.3
MapInfo.Camera.X1 = 12.2
MapInfo.Camera.Z1 = -0.3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = -6.2,
  X1 = 12,
  Y1 = 2,
  Z1 = -6.4,
  Action = 0,
  MapType = 13,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.8,
  Y0 = -2,
  Z0 = -6,
  X1 = 5.6,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 13,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 10.71,
  Y = 0.0078,
  Z = -2.9756,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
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
  X = -0.044,
  Y = 0.0078,
  Z = 15.74
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(103) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1307.lbn",
    X = 8.986572,
    Y = 0.0078,
    Z = -0.997803
  }
end
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(826) == true and CheckGameFlag(828) == false then
  RegistFieldStartScript("/script/sub01/sub_0044g.lbn")
elseif GetGameProgress() == 202 and CheckGameFlag(80) == false then
  RegistFieldStartScript("/script/event/tut_200.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
local1 = 1
MapInfo.PopPos[local1] = {
  X = 7.4734,
  Y = 0.0078,
  Z = -4.3286
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.1262,
  Y = 0.0078,
  Z = -1.3208
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10,
  Y = 0.0078,
  Z = -2.63
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 1}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 3
SetFieldBgmNo(5)
