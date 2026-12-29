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
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.25,
  Y = 0,
  Z = 1.3,
  Radius = 0.2,
  Action = 1,
  MapType = 51,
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
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 42,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/lighi-town_08.lbn",
  X = -0.6938,
  Y = 0.0078,
  Z = 1.0342,
  Rot = 1
}
if CheckGameFlag(1928) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 16,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0032e0.lbn",
    X = 1.22,
    Y = 0.0078,
    Z = -0.82,
    Rot = 0
  }
end
if CheckGameFlag(687) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 12,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0024a.lbn",
    X = 0,
    Y = 0.0078,
    Z = 0.2,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
