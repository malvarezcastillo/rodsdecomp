local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -19
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = -7.9
MapInfo.Camera.Z1 = -9.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7.8,
  Y0 = -2,
  Z0 = -20,
  X1 = -7.6,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 29,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -20,
  Y0 = -2,
  Z0 = -9.3,
  X1 = -10,
  Y1 = 2,
  Z1 = -9.1,
  Action = 0,
  MapType = 29,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -16.6,
  Y = 0.13,
  Z = -16.8,
  Radius = 0.2,
  Action = 1,
  MapType = 28,
  MapNo = 10,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 14.87,
  Y = 0.0078,
  Z = 14.8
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
if GetGameProgress() == 411 and CheckGameFlag(15) == false then
  RegistFieldStartScript("/script/event/evt_0416.lbn")
end
local1 = 1
MapInfo.PopPos[local1] = {
  X = -15.8171,
  Y = 0.0078,
  Z = -15.1873
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.9634,
  Y = 0.0078,
  Z = -16.2212
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.4934,
  Y = 0.0078,
  Z = -11.7095
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 14}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)
