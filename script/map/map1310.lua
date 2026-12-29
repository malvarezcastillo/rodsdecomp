local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.15
MapInfo.Camera.Z0 = -0.3
MapInfo.Camera.X1 = 6.2
MapInfo.Camera.Z1 = 6.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = -0.2,
  X1 = 6,
  Y1 = 2,
  Z1 = -0.4,
  Action = 0,
  MapType = 13,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.2,
  Y0 = -2,
  Z0 = 0,
  X1 = -0.4,
  Y1 = 2,
  Z1 = 6,
  Action = 0,
  MapType = 13,
  MapNo = 9,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = 6.2,
  X1 = 6,
  Y1 = 2,
  Z1 = 6.4,
  Action = 0,
  MapType = 13,
  MapNo = 14,
  PosNo = -1
}
if GetQuestID() == 88 and CheckGameFlag(1802) == true and CheckGameFlag(1803) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 4.5507,
    Y = 0.0078,
    Z = 2.1601,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub03/sub_0088g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1802,
    DisableFlag = 1803
  }
end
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
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 1.4983,
  Y = 0.0078,
  Z = 2.219
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2.458,
  Y = 0.0078,
  Z = 3.6528
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.217,
  Y = 0.0078,
  Z = 0.9741
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.7578,
  Y = 0.0078,
  Z = 2.1165
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 3
if CheckGameFlag(1527) == true and CheckGameFlag(1545) == true and CheckGameFlag(1549) == false then
  OffGameFlag(1545)
end
SetFieldBgmNo(5)
