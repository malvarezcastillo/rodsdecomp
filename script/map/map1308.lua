local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12.2
MapInfo.Camera.Z0 = -0.3
MapInfo.Camera.X1 = -5.8
MapInfo.Camera.Z1 = 6.15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = -0.2,
  X1 = -6,
  Y1 = 2,
  Z1 = -0.4,
  Action = 0,
  MapType = 13,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2,
  Z0 = 6.2,
  X1 = -6,
  Y1 = 2,
  Z1 = 6.4,
  Action = 0,
  MapType = 13,
  MapNo = 12,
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
  X = -9.6599,
  Y = 0.0078,
  Z = 1.2324
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.6201,
  Y = 0.0078,
  Z = 2.5203
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 3
if GetGameProgress() == 413 then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(5)
end
