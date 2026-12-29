local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -4.1
MapInfo.Camera.Z0 = 5.2
MapInfo.Camera.X1 = 4.1
MapInfo.Camera.Z1 = 11.7
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = 5.3,
  X1 = 4,
  Y1 = 2,
  Z1 = 5.1,
  Action = 0,
  MapType = 80,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.2,
  Y0 = -2,
  Z0 = 5.5,
  X1 = -4.4,
  Y1 = 2,
  Z1 = 11.5,
  Action = 0,
  MapType = 80,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.2,
  Y0 = -2,
  Z0 = 5.5,
  X1 = 4.4,
  Y1 = 2,
  Z1 = 11.5,
  Action = 0,
  MapType = 80,
  MapNo = 8,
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
if GetGameProgress() == 413 then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(4)
end
