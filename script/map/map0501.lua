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
  MapType = 5,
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
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 304 or GetGameProgress() == 102 or GetGameProgress() == 204 then
  SetFieldBgmNo(14)
elseif GetGameProgress() == 420 then
  SetFieldBgmNo(23)
elseif GetGameProgress() == 506 and CheckGameFlag(17) == true then
  SetFieldBgmNo(-1)
elseif CheckGameFlag(1949) == true then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(9)
end
