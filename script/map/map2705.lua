local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -12
MapInfo.Camera.Z0 = 2.5
MapInfo.Camera.X1 = -1.85
MapInfo.Camera.Z1 = 13
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8,
  Y0 = -2,
  Z0 = 2.5999999999999996,
  X1 = -2,
  Y1 = 2,
  Z1 = 2.4,
  Action = 0,
  MapType = 27,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -1.8,
  Y0 = -2,
  Z0 = 7,
  X1 = -1.6,
  Y1 = 2,
  Z1 = 13,
  Action = 0,
  MapType = 27,
  MapNo = 9,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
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
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
if GetGameProgress() == 303 and CheckGameFlag(9) == false then
  RegistFieldStartScript("/script/event/evt_0306.lbn")
elseif CheckGameFlag(844) == true and CheckGameFlag(848) == true and CheckGameFlag(847) == false then
  RegistFieldStartScript("/script/sub01/sub_0045h.lbn")
elseif CheckGameFlag(1599) == true and CheckGameFlag(1603) == true and CheckGameFlag(1602) == false then
  RegistFieldStartScript("/script/sub03/sub_0079g.lbn")
end
SetFieldBgmNo(8)
