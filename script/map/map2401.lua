local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -4
MapInfo.Camera.Z0 = -14
MapInfo.Camera.X1 = 4
MapInfo.Camera.Z1 = -7
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2.5,
  Z0 = -6.9,
  X1 = 4,
  Y1 = 2,
  Z1 = -6.7,
  Action = 0,
  MapType = 24,
  MapNo = 2,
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
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
if GetGameProgress() == 802 and CheckGameFlag(25) == false then
  RegistFieldStartScript("/script/event/evt_0804.lbn")
end
if GetGameProgress() == 802 then
  SetFieldBgmNo(12)
elseif GetGameProgress() == 803 then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(8)
end
