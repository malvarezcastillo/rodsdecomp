local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.2,
  Y0 = -2,
  Z0 = -18,
  X1 = -6.4,
  Y1 = 2,
  Z1 = -7,
  Action = 0,
  MapType = 1,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.2,
  Y0 = -2,
  Z0 = -18,
  X1 = 6.4,
  Y1 = 2,
  Z1 = -7,
  Action = 0,
  MapType = 1,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = -6.8,
  X1 = 6,
  Y1 = 2,
  Z1 = -6.6,
  Action = 0,
  MapType = 1,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = -14.8,
  Radius = 0.2,
  Action = 1,
  MapType = 11,
  MapNo = 10,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -14.3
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
  X = -0.0078,
  Y = 0.0078,
  Z = 1.75
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 12,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0012a.lbn",
  X = 0.6,
  Y = 0.0078,
  Z = -11.3
}
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(1933) == true and CheckGameFlag(1934) == false then
  RegistFieldStartScript("/script/sub02/sub_0059b.lbn")
elseif CheckGameFlag(1940) == true and CheckGameFlag(1941) == false then
  RegistFieldStartScript("/script/sub02/sub_0059f.lbn")
end
SetFieldBgmNo(2)
