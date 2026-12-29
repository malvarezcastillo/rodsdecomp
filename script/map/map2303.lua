local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -9,
  Y = 0.0078,
  Z = 9,
  Radius = 0.2,
  Action = 1,
  MapType = 23,
  MapNo = 0,
  PosNo = 1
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
  X = 0,
  Y = 0.0078,
  Z = -2.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
if GetGameProgress() == 802 and CheckGameFlag(305) == false then
  RegistFieldStartScript("/script/event/labo2_evt_005.lbn")
end
local1 = 1
MapInfo.PopPos[local1] = {
  X = -9.9399,
  Y = 0.0078,
  Z = 8.0494
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.0601,
  Y = 0.0078,
  Z = 8.0494
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.0601,
  Y = 0.0078,
  Z = 10.03
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.9399,
  Y = 0.0078,
  Z = 10.03
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 32}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 15}
MapInfo.PopEnmNum = local1
if GetGameProgress() < 900 then
  MapInfo.PopNum = 0
  MapInfo.PopTime = 0
else
  MapInfo.PopNum = 2
  MapInfo.PopTime = 8
end
SetFieldBgmNo(8)
