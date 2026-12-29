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
  MapType = 43,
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
if GetGameProgress() >= 1400 and CheckGameFlag(1887) == false and (SearchPartyMember(1) == true or CheckGameFlag(1885) == true) then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 60,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0094a.lbn",
    X = -0.58,
    Y = 0.0078,
    Z = 0.95
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
