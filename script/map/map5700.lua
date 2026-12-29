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
  X = 0.88,
  Y = 0,
  Z = 0.96,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.4,
  Y = 0.0078,
  Z = 0.25
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 6,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/guild/gld_aco.lbn",
  X = -0.42,
  Y = 0.0078,
  Z = -0.55,
  Rot = 1
}
if GetGameProgress() >= 1400 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 78,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/root_sham.lbn",
    X = -0.863281,
    Y = 0.007812,
    Z = 0.238525,
    Rot = 1
  }
end
if GetGameProgress() >= 1400 and CheckGameFlag(1835) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 85,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/guild/gld_shm.lbn",
    X = -0.33252,
    Y = 0.007812,
    Z = 0.925293,
    Rot = 1
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 3,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0084a.lbn",
  X = 0.316406,
  Y = 0.00781,
  Z = -0.616943,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 86,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub03/sub_0073a.lbn",
  X = 0.660645,
  Y = 0.007812,
  Z = -0.297363,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 24,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub01/sub_0049a.lbn",
  X = 1.016602,
  Y = 0.00781,
  Z = 0.049805,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(9)
