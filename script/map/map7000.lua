local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3
MapInfo.Camera.Z0 = -3
MapInfo.Camera.X1 = 3
MapInfo.Camera.Z1 = 3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = 0.8,
  Radius = 0.2,
  Action = 1,
  MapType = 87,
  MapNo = 0,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -0.15
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -0.6
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 7,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/multi_00.lbn",
  X = 0,
  Y = 0.0078,
  Z = -1.2
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 69,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/multi_charMake.lbn",
  X = 0.6972,
  Y = 0.0078,
  Z = -0.0214,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 20,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/msg_savekafra.lbn",
  X = -0.697,
  Y = 0.0029,
  Z = -0.0214,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(8)
