local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 4
MapInfo.Camera.Z0 = -4.2
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = 4
local1 = 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 10,
  Y = 0.0078,
  Z = 0,
  Radius = 0.2,
  Action = 1,
  MapType = 8,
  MapNo = 0,
  PosNo = 3
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 10,
  Y0 = -2,
  Z0 = -4.1,
  X1 = 7,
  Y1 = 0.2,
  Z1 = -4.3,
  Action = 0,
  MapType = 14,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = 0.3,
  Z0 = -4.1,
  X1 = 6,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 14,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 12,
  Y0 = -2,
  Z0 = 4.1,
  X1 = 7,
  Y1 = 0.2,
  Z1 = 4.3,
  Action = 0,
  MapType = 14,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = 0.3,
  Z0 = 4.1,
  X1 = 6,
  Y1 = 2,
  Z1 = 4.3,
  Action = 0,
  MapType = 14,
  MapNo = 8,
  PosNo = -1
}
if CheckGameFlag(853) == true and CheckGameFlag(856) == false and SearchPartyMember(1) == true and SearchPartyMember(2) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 9.0698,
    Y = 0.0078,
    Z = -2.3696,
    Radius = 1,
    Action = 2,
    Script = "/script/sub01/sub_0046g.lbn",
    GameProgL = 0,
    GameProgH = 200000,
    EnableFlag = 852,
    DisableFlag = 856
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 9.5,
  Y = 0.0078,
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
  X = -20.1012,
  Y = 0.5078,
  Z = -9.5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 6.4956,
  Y = 0.5078,
  Z = -1.4507
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.2141,
  Y = 0.5078,
  Z = 1.5305
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.0547,
  Y = 0.0078,
  Z = -2.9458
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.8181,
  Y = 0.0078,
  Z = 2.1094
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 41}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
