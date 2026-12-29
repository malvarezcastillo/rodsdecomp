local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.2
MapInfo.Camera.Z0 = -0.2
MapInfo.Camera.X1 = 0.15
MapInfo.Camera.Z1 = 6.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.2,
  Y0 = -2,
  Z0 = 0,
  X1 = 0.4,
  Y1 = 2,
  Z1 = 6,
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
  X = -4.3665,
  Y = 0.0078,
  Z = 1.4968
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.136,
  Y = 0.0078,
  Z = 3.4077
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.6909,
  Y = 0.0078,
  Z = 3.019
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
MapInfo.PopEnmNum = local1
if CheckGameFlag(1944) == true and CheckGameFlag(1945) == false then
  MapInfo.PopNum = 0
  MapInfo.PopTime = 0
else
  MapInfo.PopNum = 3
  MapInfo.PopTime = 3
end
if CheckGameFlag(1944) == true and CheckGameFlag(1945) == false then
  RegistFieldStartScript("/script/sub02/sub_0055c.lbn")
end
if CheckGameFlag(1527) == true then
  OnGameFlag(1545)
end
if CheckGameFlag(1527) == true and CheckGameFlag(1545) == true and CheckGameFlag(1549) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
  RegistFieldStartScript("/script/sub03/sub_0074g.lbn")
end
SetFieldBgmNo(5)
