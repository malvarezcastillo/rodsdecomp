local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.25,
  Y = 0,
  Z = 1.3,
  Radius = 0.2,
  Action = 1,
  MapType = 84,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.415,
  Y = 0.0078,
  Z = 0.7993
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 12,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0075g.lbn",
  X = -0.884277,
  Y = 0.00781,
  Z = 0.953369,
  Rot = 1
}
if CheckGameFlag(688) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 39,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0025a.lbn",
    X = 0.989502,
    Y = 0.00781,
    Z = -0.429199,
    Rot = 0
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 41,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/pro0200_08.lbn",
  X = -0.087,
  Y = 0.0078,
  Z = -0.01,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
