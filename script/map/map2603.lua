local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.95
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 12.2
MapInfo.Camera.Z1 = -6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.9,
  Y0 = -2,
  Z0 = -12,
  X1 = 5.7,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 26,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = -5.9,
  X1 = 12,
  Y1 = 2,
  Z1 = -5.7,
  Action = 0,
  MapType = 26,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 12.2,
  Y = 0.0078,
  Z = -10.95,
  Radius = 0.2,
  Action = 1,
  MapType = 25,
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
  X = -10.7,
  Y = 0.0078,
  Z = -10.5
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
  X = 9.2517,
  Y = 0.0078,
  Z = 11.2212
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.0305,
  Y = 0.0078,
  Z = -9.5425
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.9829,
  Y = 0.0078,
  Z = -9.5425
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.2517,
  Y = 0.0078,
  Z = -7.1926
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
if CheckGameFlag(551) == true and CheckGameFlag(552) == true and CheckGameFlag(553) == false then
  RegistFieldStartScript("/script/sub01/sub_0030e.lbn")
end
SetFieldBgmNo(8)
