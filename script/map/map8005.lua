local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 5.8
MapInfo.Camera.Z0 = -3.8
MapInfo.Camera.X1 = 10.2
MapInfo.Camera.Z1 = 3.6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = -2,
  Z0 = -3.7,
  X1 = 11,
  Y1 = 2,
  Z1 = -3.9,
  Action = 0,
  MapType = 80,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = -2,
  Z0 = 3.7,
  X1 = 11,
  Y1 = 2,
  Z1 = 3.9,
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
