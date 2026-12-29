local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -20
MapInfo.Camera.Z0 = 6.2
MapInfo.Camera.X1 = -6.4
MapInfo.Camera.Z1 = 20
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -20,
  Y0 = -2,
  Z0 = 6.3,
  X1 = -6.5,
  Y1 = 2,
  Z1 = 6.1,
  Action = 0,
  MapType = 10,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.3,
  Y0 = -2,
  Z0 = 6.5,
  X1 = -6.1,
  Y1 = 2,
  Z1 = 20,
  Action = 0,
  MapType = 10,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -12.5164,
  Y = 0.0078,
  Z = 17.1245,
  Radius = 0.2,
  Action = 1,
  MapType = 78,
  MapNo = 3,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -12.5,
  Y = 0.0078,
  Z = 16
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
  X = 12.0144,
  Y = 0.0078,
  Z = -10.8749
}
MapInfo.PosNum = local1
local1 = 0
local1 = 1
MapInfo.PopPos[local1] = {
  X = -12.5864,
  Y = 0.0078,
  Z = 9.2622
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10.5339,
  Y = 0.0078,
  Z = 9.0752
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.5679,
  Y = 0.0078,
  Z = 13.2109
}
MapInfo.PopPosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 56}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 57}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
