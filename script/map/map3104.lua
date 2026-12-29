local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4.05
MapInfo.Camera.Z0 = -4
MapInfo.Camera.X1 = 4.05
MapInfo.Camera.Z1 = 4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.1,
  Y0 = -2,
  Z0 = -8,
  X1 = -4.3,
  Y1 = 4,
  Z1 = 2,
  Action = 0,
  MapType = 31,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.1,
  Y0 = -2,
  Z0 = -2,
  X1 = 4.3,
  Y1 = 4,
  Z1 = 2,
  Action = 0,
  MapType = 31,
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 2.73217,
  Y = 0.0078,
  Z = 1.326416
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.96118,
  Y = 0.0078,
  Z = -1.91015
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.25219,
  Y = 0.0078,
  Z = -2.82251
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 50}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
if CheckGameFlag(1949) == true then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(7)
end
