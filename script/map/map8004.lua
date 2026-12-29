local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -4.2
MapInfo.Camera.Z0 = -3.7
MapInfo.Camera.X1 = 4.2
MapInfo.Camera.Z1 = 5.6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = 5.7,
  X1 = 4,
  Y1 = 2,
  Z1 = 5.9,
  Action = 0,
  MapType = 80,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0,
  Z = 9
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
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
if GetGameProgress() == 416 then
  RegistFieldStartScript("/script/event/evt_0457.lbn")
elseif CheckGameFlag(808) == true and CheckGameFlag(811) == false and (GetJobLevel(0) >= 20 and GetJob(0) == 5 or GetJob(0) == 12) then
  RegistFieldStartScript("/script/sub01/sub_0042g.lbn")
end
SetFieldBgmNo(4)
