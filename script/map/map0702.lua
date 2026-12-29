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
  X = 1.2,
  Y = 0,
  Z = -0.35,
  Radius = 0.2,
  Action = 1,
  MapType = 7,
  MapNo = 0,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -1,
  Y = 0,
  Z = -0.14999999999999997
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1.02,
  Y = 0.078,
  Z = -1.16
}
MapInfo.PosNum = local1
local1 = 0
if IsGuildMember(3) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 3,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/event/mes_viseruk.lbn",
    X = -0.63,
    Y = 0.0078,
    Z = 0.0085,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(9)
