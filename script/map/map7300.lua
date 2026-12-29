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
if GetGameProgress() >= 1400 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0,
    Y = -0.205078,
    Z = 3.897217,
    Radius = 0.2,
    Action = 1,
    MapType = 30,
    MapNo = 1,
    PosNo = 1
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1.0078,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.5056,
  Z = -7.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
if GetGameProgress() == 1100 then
  RegistFieldStartScript("/script/event/evt_1100.lbn")
elseif GetGameProgress() >= 1400 and SearchPartyMember(1) == true and CheckGameFlag(1870) == false then
  RegistFieldStartScript("/script/sub04/sub_0095.lbn")
end
if GetGameProgress() == 1100 then
  SetFieldBgmNo(7)
elseif GetGameProgress() == 1200 then
  SetFieldBgmNo(17)
elseif GetGameProgress() == 1300 then
  SetFieldBgmNo(-1)
else
  SetFieldBgmNo(7)
end
