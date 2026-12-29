local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -6.9
MapInfo.Camera.Z0 = -8.3
MapInfo.Camera.X1 = -20
MapInfo.Camera.Z1 = 2.6
local1 = 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -15.85,
  Y = 0.0078,
  Z = -2.6,
  Radius = 0.2,
  Action = 1,
  MapType = 13,
  MapNo = 7,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -9.6,
  Y0 = -2,
  Z0 = -8.1,
  X1 = -11.1,
  Y1 = 2,
  Z1 = -8.3,
  Action = 0,
  MapType = 2,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.9,
  Y0 = -2,
  Z0 = -3,
  X1 = -6.7,
  Y1 = 2,
  Z1 = -2,
  Action = 0,
  MapType = 2,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -10.8,
  Y0 = -2,
  Z0 = 2.6,
  X1 = -9.7,
  Y1 = 2,
  Z1 = 2.8,
  Action = 0,
  MapType = 2,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -5.2375,
  Y = 0,
  Z = -6.6381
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
  X = 10.110000000000001,
  Y = 0.0078,
  Z = -3.5756
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 4,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/pro0200_03.lbn",
  X = -10.8145,
  Y = 0.0078,
  Z = -2.2334
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 200 then
  SetFieldBgmNo(13)
else
  SetFieldBgmNo(2)
end
