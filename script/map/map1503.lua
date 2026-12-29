local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12.2
MapInfo.Camera.Z0 = -4.3
MapInfo.Camera.X1 = -3.8
MapInfo.Camera.Z1 = 4.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = 0,
  Z0 = -4.2,
  X1 = -4,
  Y1 = 2,
  Z1 = -4.4,
  Action = 0,
  MapType = 15,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = 0,
  Z0 = 4.2,
  X1 = -4,
  Y1 = 2,
  Z1 = 4.4,
  Action = 0,
  MapType = 15,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -10.3918,
  Y = 0.0078,
  Z = 0,
  Radius = 0.2,
  Action = 1,
  MapType = 25,
  MapNo = 6,
  PosNo = 3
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
  X = -8.5,
  Y = 0.0078,
  Z = 11.4
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 18,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/msg_savekafra.lbn",
  X = -10.15,
  Y = 0.0029,
  Z = -0.4,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -6.3511,
  Y = 0.5078,
  Z = -1.3967
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.0085,
  Y = 0.5078,
  Z = 0.9475
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 63}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 12
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
