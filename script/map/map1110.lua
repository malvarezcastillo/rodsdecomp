local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3.25
MapInfo.Camera.Z0 = -4
MapInfo.Camera.X1 = 3.25
MapInfo.Camera.Z1 = 3.25
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.2,
  Y0 = -2,
  Z0 = -3,
  X1 = -3.4,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 11,
  MapNo = 2,
  PosNo = 4
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.2,
  Y0 = -2,
  Z0 = -3,
  X1 = 3.4,
  Y1 = 2,
  Z1 = 3,
  Action = 0,
  MapType = 11,
  MapNo = 2,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.075,
  Y = 0.0078,
  Z = -3.65,
  Radius = 0.2,
  Action = 1,
  MapType = 78,
  MapNo = 7,
  PosNo = 5
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.15,
  Y = 0.0078,
  Z = 3.3,
  Radius = 0.2,
  Action = 1,
  MapType = 91,
  MapNo = 0,
  PosNo = 0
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -11.4673,
  Y = 0.0078,
  Z = 11.3404
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.0171,
  Y = 0.0078,
  Z = -12.4895
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 14
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 34,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/pro0200_19.lbn",
  X = -0.672,
  Y = 0.0078,
  Z = -2.8,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
