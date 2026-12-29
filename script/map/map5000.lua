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
  X = 0.7,
  Y = 0,
  Z = 1.05,
  Radius = 0.2,
  Action = 1,
  MapType = 93,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -1.02,
  Y = 0.0078,
  Z = -1.44
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 28,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_jun_smy.lbn",
  X = 0.854,
  Y = 0.0078,
  Z = -0.0801
}
if GetGameProgress() < 603 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 62,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/juno_eventnpc_00.lbn",
    X = -0.5,
    Y = 0.0078,
    Z = -0.149902,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 601 then
  RegistFieldStartScript("/script/event/evt_0603.lbn")
elseif GetGameProgress() == 603 then
  RegistFieldStartScript("/script/event/evt_0607.lbn")
end
SetFieldBgmNo(3)
