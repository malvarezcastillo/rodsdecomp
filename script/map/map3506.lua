local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.15
MapInfo.Camera.Z0 = 2.7
MapInfo.Camera.X1 = 5
MapInfo.Camera.Z1 = 10
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2.5,
  Z0 = 2.8,
  X1 = -1,
  Y1 = 2,
  Z1 = 2.6,
  Action = 0,
  MapType = 35,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.4,
  Y0 = -2.5,
  Z0 = 6,
  X1 = -3.2,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 35,
  MapNo = 5,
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
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -0.4607,
  Y = 0.0078,
  Z = 5.0178
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.4448,
  Y = 0.0078,
  Z = 6.614
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.78,
  Y = 0.0078,
  Z = 7.0671
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.1265,
  Y = 0.0078,
  Z = 7.7383
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
if GetGameProgress() >= 415 then
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 9}
end
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 3
SetFieldBgmNo(4)
