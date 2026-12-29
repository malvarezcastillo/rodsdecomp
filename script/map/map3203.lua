local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = 0.5
MapInfo.Camera.Z0 = -7
MapInfo.Camera.X1 = 8.5
MapInfo.Camera.Z1 = 3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.5,
  Y0 = -2,
  Z0 = 3.1,
  X1 = 8.5,
  Y1 = 2,
  Z1 = 3.3000000000000003,
  Action = 0,
  MapType = 32,
  MapNo = 2,
  PosNo = -1
}
if GetGameProgress() >= 1000 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 1.5,
    Y = 0.0078,
    Z = -6.1379,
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
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -6
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
if GetGameProgress() == 901 and CheckGameFlag(27) == false then
  RegistFieldStartScript("/script/event/evt_0902.lbn")
elseif GetGameProgress() > 1000 then
  RegistFieldStartScript("/script/event/gla_evt_002.lbn")
end
if GetGameProgress() == 901 and CheckGameFlag(27) == true or GetGameProgress() == 902 and CheckGameFlag(27) == true then
elseif GetGameProgress() == 1000 then
  SetFieldBgmNo(12)
elseif CheckGameFlag(1949) == true then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(7)
end
