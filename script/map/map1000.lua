local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -20
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = -6.4
MapInfo.Camera.Z1 = -6.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.3,
  Y0 = -2,
  Z0 = -20,
  X1 = -6.1,
  Y1 = 2,
  Z1 = -6.5,
  Action = 0,
  MapType = 10,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -20,
  Y0 = -2,
  Z0 = -6.3,
  X1 = -6.5,
  Y1 = 2,
  Z1 = -6.1,
  Action = 0,
  MapType = 10,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -14.2,
  Y = 0.0078,
  Z = -14.05,
  Radius = 0.2,
  Action = 1,
  MapType = 28,
  MapNo = 0,
  PosNo = 3
}
if CheckGameFlag(507) == true and CheckGameFlag(509) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -13.486,
    Y = 0.0078,
    Z = -12.383,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub00/sub_0013e.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 507,
    DisableFlag = 509
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -13,
  Y = 0.2,
  Z = -9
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
  X = -15.02,
  Y = 0.0078,
  Z = -16.0955
}
MapInfo.PosNum = local1
if CheckGameFlag(829) == true and CheckGameFlag(830) == false then
  RegistFieldStartScript("/script/sub01/sub_0044i.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
local1 = 1
MapInfo.PopPos[local1] = {
  X = -12.9812,
  Y = 0.0078,
  Z = -14.765
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -13.871,
  Y = 0.0078,
  Z = -11.1941
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -13.8271,
  Y = 0.0078,
  Z = -7.8103
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.7632,
  Y = 0.0078,
  Z = -13.1313
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.6316,
  Y = 0.0078,
  Z = -8.7227
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 11}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 38}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 5
MapInfo.PopTime = 1
SetFieldBgmNo(5)
