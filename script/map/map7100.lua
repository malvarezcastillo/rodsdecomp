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
  X = 0.67,
  Y = 0,
  Z = 1.02,
  Radius = 0.2,
  Action = 1,
  MapType = 90,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 6.08,
  Y = 1.0078,
  Z = 8.03
}
MapInfo.PosNum = local1
if GetGameProgress() == 302 and CheckGameFlag(53) == false then
  RegistFieldStartScript("/script/event/evt_0303.lbn")
end
if GetGameProgress() == 304 then
  SetFieldBgmNo(-1)
elseif GetGameProgress() == 901 and CheckGameFlag(27) == true or GetGameProgress() == 902 and CheckGameFlag(27) == true then
else
  SetFieldBgmNo(9)
end
