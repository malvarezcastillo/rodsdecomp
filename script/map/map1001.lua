local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.6
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = 6.6
MapInfo.Camera.Z1 = -6.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.7,
  Y0 = -2,
  Z0 = -20,
  X1 = -6.9,
  Y1 = 2,
  Z1 = -6.5,
  Action = 0,
  MapType = 10,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.7,
  Y0 = -2,
  Z0 = -20,
  X1 = 6.9,
  Y1 = 2,
  Z1 = -6.5,
  Action = 0,
  MapType = 10,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.5,
  Y0 = -2,
  Z0 = -6.3,
  X1 = 6.5,
  Y1 = 2,
  Z1 = -6.1,
  Action = 0,
  MapType = 10,
  MapNo = 4,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.2,
  Z = -9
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
  X = -3.2778,
  Y = 0.0078,
  Z = -14.1182
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.1577,
  Y = 0.0078,
  Z = -10.3584
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.552,
  Y = 0.0078,
  Z = -12.1443
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.3943,
  Y = 0.0078,
  Z = -7.9177
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.5156,
  Y = 0.0078,
  Z = -10.0234
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 61}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 5
MapInfo.PopTime = 1
if GetGameProgress() == 404 and CheckGameFlag(12) == false then
  SetFieldBgmNo(6)
else
  SetFieldBgmNo(5)
end
