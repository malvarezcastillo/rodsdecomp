local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -2.0500000000000003
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 2.0500000000000003
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2.1,
  Y0 = -2,
  Z0 = -9,
  X1 = 2.3000000000000003,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 20,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.1,
  Y0 = -2,
  Z0 = -9,
  X1 = -2.3000000000000003,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 20,
  MapNo = 3,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.12,
  Y = 0,
  Z = 1.6157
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
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -0.5,
  Y = 0.2373,
  Z = -0.0586
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0,
  Y = 0.2373,
  Z = -0.0586
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.5,
  Y = 0.2373,
  Z = -0.0586
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
MapInfo.PopEnmNum = local1
if GetGameProgress() == 401 and CheckGameFlag(328) == false and CheckGameFlag(327) == true then
  RegistFieldStartScript("/script/event/evt_0424.lbn")
end
MapInfo.PopNum = 2
MapInfo.PopTime = 20
SetFieldBgmNo(4)
