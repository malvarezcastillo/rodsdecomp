local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -4
MapInfo.Camera.Z0 = -10
MapInfo.Camera.X1 = 4.05
MapInfo.Camera.Z1 = -4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.1,
  Y0 = -2,
  Z0 = -7,
  X1 = 4.3,
  Y1 = 4,
  Z1 = -5,
  Action = 0,
  MapType = 31,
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
if CheckGameFlag(320) == true and CheckGameFlag(321) == false then
  RegistFieldStartScript("/script/event/evt_0913.lbn")
end
SetFieldBgmNo(7)
