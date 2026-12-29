local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2.95
MapInfo.Camera.Z0 = 2.8
MapInfo.Camera.X1 = 9.2
MapInfo.Camera.Z1 = 11.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2.9,
  Y0 = -2,
  Z0 = 15,
  X1 = 2.8,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 17,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 15,
  Y0 = -2,
  Z0 = 2.9,
  X1 = 0,
  Y1 = 2,
  Z1 = 2.8,
  Action = 0,
  MapType = 17,
  MapNo = 5,
  PosNo = -1
}
if CheckGameFlag(1918) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 7.5164,
    Y = 0.0078,
    Z = 10.1006,
    Radius = 0.2,
    Action = 1,
    MapType = 79,
    MapNo = 16,
    PosNo = 3
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.09999999999999998,
  Y = 0.0078,
  Z = -3.4000000000000004
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 6.0618,
  Y = 0.0078,
  Z = 6.7888
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.1057,
  Y = 0.0078,
  Z = 5.6011
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 40}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 4
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
