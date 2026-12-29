local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.9
MapInfo.Camera.Z0 = -11.7
MapInfo.Camera.X1 = 11.2
MapInfo.Camera.Z1 = -3.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.8,
  Y0 = -2,
  Z0 = -11.5,
  X1 = 3.6,
  Y1 = 2,
  Z1 = -3.5,
  Action = 0,
  MapType = 80,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = -2,
  Z0 = -3.3,
  X1 = 11,
  Y1 = 2,
  Z1 = -3.1,
  Action = 0,
  MapType = 80,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0,
  Z = 9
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
  X = 6.3,
  Y = 0.0078,
  Z = -8.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.1,
  Y = 0.0078,
  Z = -8.8
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.7,
  Y = 0.0078,
  Z = -6.8
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 43}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 44}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 12
if GetGameProgress() == 413 then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(4)
end
