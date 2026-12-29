local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.2
MapInfo.Camera.Z0 = -6.3
MapInfo.Camera.X1 = 6.15
MapInfo.Camera.Z1 = 0.050000000000000044
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = -6.2,
  X1 = 6,
  Y1 = 2,
  Z1 = -6.4,
  Action = 0,
  MapType = 13,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.2,
  Y0 = -2,
  Z0 = -6,
  X1 = 6.4,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 13,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = 0.2,
  X1 = 6,
  Y1 = 2,
  Z1 = 0.4,
  Action = 0,
  MapType = 13,
  MapNo = 10,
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
  X = 3.3206,
  Y = 0.0078,
  Z = -4.7478
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.8098,
  Y = 0.0078,
  Z = -5.1252
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.7654,
  Y = 0.0078,
  Z = -2.8113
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
MapInfo.PopTime = 6
if GetGameProgress() == 413 then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(5)
end
