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
  X = -0.5,
  Y = 0.0078,
  Z = 0.53,
  Radius = 0.2,
  Action = 1,
  MapType = 6,
  MapNo = 0,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.3,
  Y = 0.0078,
  Z = 0.12
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0.14,
  Y = 0.0078,
  Z = -1.088
}
MapInfo.PosNum = local1
local1 = 0
if IsGuildMember(1) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 1,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/event/mes_heroine.lbn",
    X = 0.13,
    Y = 0.0078,
    Z = -0.17,
    Rot = 0
  }
end
if GetGameProgress() >= 601 and GetGameProgress() < 700 and IsGuildMember(4) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 4,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/event/mes_liciru.lbn",
    X = 0.44,
    Y = 0.007812,
    Z = 0.89,
    Rot = 3
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 420 then
  SetFieldBgmNo(23)
else
  SetFieldBgmNo(9)
end
