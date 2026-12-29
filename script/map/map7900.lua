local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3.5
MapInfo.Camera.Z0 = -3.5
MapInfo.Camera.X1 = 3.5
MapInfo.Camera.Z1 = 3.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = -3.2,
  X1 = 4,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 79,
  MapNo = 16,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = 3.2,
  X1 = 4,
  Y1 = 2,
  Z1 = 3.4,
  Action = 0,
  MapType = 79,
  MapNo = 1,
  PosNo = 4
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1,
  Y = 1,
  Z = 1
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
  X = 0,
  Y = 0.0078,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -3
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(1919) == false then
  local1 = 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 53,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0031e.lbn",
    X = -0.2,
    Y = 0.0078,
    Z = -2.5,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
