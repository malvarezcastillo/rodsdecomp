local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = 5
MapInfo.Camera.X1 = -5
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = 4.8,
  X1 = -5,
  Y1 = 2,
  Z1 = 4.6,
  Action = 0,
  MapType = 0,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.8,
  Y0 = -2,
  Z0 = 5,
  X1 = -4.6,
  Y1 = 2,
  Z1 = 15,
  Action = 0,
  MapType = 0,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -6.5,
  Y = 1.0078,
  Z = 7.1,
  Radius = 0.2,
  Action = 1,
  MapType = 37,
  MapNo = 0,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -9.318115,
  Y = 1.507812,
  Z = -6.51001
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
  X = 0.3326,
  Y = 0.0078,
  Z = 0.7371
}
MapInfo.PosNum = local1
if GetGameProgress() == 505 then
  SetFieldBgmNo(13)
elseif GetGameProgress() == 1200 then
  SetFieldBgmNo(21)
else
  SetFieldBgmNo(2)
end
