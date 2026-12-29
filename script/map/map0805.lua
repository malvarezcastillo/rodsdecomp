local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 7.85
MapInfo.Camera.Z0 = -4.3
MapInfo.Camera.X1 = 21
MapInfo.Camera.Z1 = 8.6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = -2,
  Z0 = 8.7,
  X1 = 21,
  Y1 = 2,
  Z1 = 8.9,
  Action = 0,
  MapType = 8,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7.8,
  Y0 = -2,
  Z0 = 0,
  X1 = 7.6,
  Y1 = 2,
  Z1 = 9,
  Action = 0,
  MapType = 8,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = -2,
  Z0 = -4.2,
  X1 = 21,
  Y1 = 2,
  Z1 = -4.4,
  Action = 0,
  MapType = 8,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 20.5,
  Y = 0.0078,
  Z = 3.9,
  Radius = 0.2,
  Action = 1,
  MapType = 90,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 20,
  Y = 0.2,
  Z = 4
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
  X = -11.4,
  Y = 1.0078,
  Z = 0.1
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 17.0176,
  Y = 0.0078,
  Z = -1.332
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 13.2327,
  Y = 0.0078,
  Z = 1.9871
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 17.0725,
  Y = 0.0078,
  Z = 3.5659
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 59}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 27}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 28}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 36}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 4}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 4
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
