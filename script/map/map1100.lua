local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -3
MapInfo.Camera.Z0 = -3
MapInfo.Camera.X1 = 3
MapInfo.Camera.Z1 = 3.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = 3.2,
  X1 = 3,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 11,
  MapNo = 9,
  PosNo = 1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 1.717,
  Y = 0.5078,
  Z = -1.579,
  Radius = 1.5,
  Action = 2,
  Script = "/script/sub02/sub_0063g.lbn",
  GameProgL = 0,
  GameProgH = 2000,
  EnableFlag = 1221,
  DisableFlag = 1224
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = -3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 0,
  Z = 0
}
MapInfo.PosNum = local1
if CheckGameFlag(1934) == true and CheckGameFlag(1940) == false then
  RegistFieldStartScript("/script/sub02/sub_0059c.lbn")
elseif SearchPartyMember(2) == true and SearchPartyMember(3) == true and CheckGameFlag(1101) == true and CheckGameFlag(1104) == false then
  RegistFieldStartScript("/script/sub02/sub_0058f.lbn")
elseif CheckGameFlag(1834) == true and CheckGameFlag(1837) == false then
  RegistFieldStartScript("/script/sub04/sub_0091g.lbn")
end
SetFieldBgmNo(5)
