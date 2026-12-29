local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -6.9
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 7.3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -8.05,
  Y = 0,
  Z = -7.145,
  Radius = 0.4,
  Action = 1,
  MapType = 19,
  MapNo = 1,
  PosNo = 0
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -8.05,
  Y = 0,
  Z = 7.4822,
  Radius = 0.4,
  Action = 1,
  MapType = 18,
  MapNo = 2,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -4.03,
  Y = 0,
  Z = 6.62
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3.6,
  Y = 0,
  Z = -9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -8.0564,
  Y = 0.0286,
  Z = -4
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.0564,
  Y = 0.0286,
  Z = -2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.0564,
  Y = 0.0286,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.0564,
  Y = 0.0286,
  Z = 2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.0564,
  Y = 0.0286,
  Z = 3
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
if GetGameProgress() == 401 and CheckGameFlag(329) == false and CheckGameFlag(328) == true then
  RegistFieldStartScript("/script/event/evt_0426.lbn")
end
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(4)
