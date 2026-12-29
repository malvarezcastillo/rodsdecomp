local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -2.9
MapInfo.Camera.Z0 = -7.9
MapInfo.Camera.X1 = -1000
MapInfo.Camera.Z1 = -1000
local1 = 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -10.55,
  Y = 0.0078,
  Z = -17.1,
  Radius = 0.2,
  Action = 1,
  MapType = 64,
  MapNo = 0,
  PosNo = 1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.7,
  Y0 = -2,
  Z0 = -17.9,
  X1 = -2.9,
  Y1 = 2,
  Z1 = -16.4,
  Action = 0,
  MapType = 2,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9.6,
  Y0 = -2,
  Z0 = -7.9,
  X1 = -11.1,
  Y1 = 2,
  Z1 = -7.7,
  Action = 0,
  MapType = 2,
  MapNo = 3,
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
  X = 0.2136,
  Y = 0.0078,
  Z = 0.7009
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/pro0200_04.lbn",
  X = -7.655,
  Y = 0.0078,
  Z = -15.1416
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 35,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = -9.6526,
  Y = 0.0078,
  Z = -17.1433,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 205 and CheckGameFlag(34) == false then
  RegistFieldStartScript("/script/event/evt_0218.lbn")
end
SetFieldBgmNo(2)
