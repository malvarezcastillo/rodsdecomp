local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -5
MapInfo.Camera.Z0 = -5
MapInfo.Camera.X1 = 5
MapInfo.Camera.Z1 = 5
local1 = 0
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 6.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0.3268,
  Y = 0.0078,
  Z = 1.2886
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 0
MapInfo.FixNpcInfoNum = local1
RegistFieldStartScript("/script/event/airship.lbn")
if GetGameProgress() == 700 and CheckGameFlag(1918) == false then
  RegistFieldStartScript("/script/sub01/sub_0031a.lbn")
elseif GetGameProgress() == 601 and CheckGameFlag(18) == false then
  RegistFieldStartScript("/script/event/evt_0602.lbn")
elseif GetGameProgress() == 605 and CheckGameFlag(57) == false then
  RegistFieldStartScript("/script/event/evt_0614.lbn")
end
if GetGameProgress() == 601 and CheckGameFlag(18) == false then
  SetFieldBgmNo(-1)
elseif GetGameProgress() == 605 and CheckGameFlag(57) == false then
  SetFieldBgmNo(-1)
else
  SetFieldBgmNo(-1)
end
