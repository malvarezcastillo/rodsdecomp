local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.95
MapInfo.Camera.Z0 = -12.2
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
  MapType = 13,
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
  MapType = 13,
  MapNo = 7,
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
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 6.9753,
  Y = 0.0078,
  Z = -10.1003
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.55,
  Y = 0.0078,
  Z = -8.301
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.7214,
  Y = 0.0078,
  Z = -10.0674
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.6614,
  Y = 0.0078,
  Z = -7.9995
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 3
if GetGameProgress() == 803 then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(5)
end
