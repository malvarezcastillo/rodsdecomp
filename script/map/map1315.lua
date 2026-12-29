local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.85
MapInfo.Camera.Z0 = 5.7
MapInfo.Camera.X1 = 12.2
MapInfo.Camera.Z1 = 12.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2,
  Z0 = 5.8,
  X1 = 12,
  Y1 = 2,
  Z1 = 5.6,
  Action = 0,
  MapType = 13,
  MapNo = 11,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.8,
  Y0 = -2,
  Z0 = 6,
  X1 = 5.6,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 13,
  MapNo = 14,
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
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 7.3994,
  Y = 0.0078,
  Z = 7.501
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.2961,
  Y = 0.0078,
  Z = 10.1836
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.3911,
  Y = 0.0078,
  Z = 7.21
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 2
if CheckGameFlag(1527) == true and CheckGameFlag(1546) == true and CheckGameFlag(1551) == false then
  OffGameFlag(1546)
end
SetFieldBgmNo(5)
