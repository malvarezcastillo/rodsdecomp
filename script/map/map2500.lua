local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -11.2
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = -3.75
MapInfo.Camera.Z1 = -4.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.5,
  Y0 = -2.5,
  Z0 = -7,
  X1 = -3.7,
  Y1 = 2,
  Z1 = -4,
  Action = 0,
  MapType = 25,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -11.2,
  Y = 0.0078,
  Z = -10.5,
  Radius = 0.2,
  Action = 1,
  MapType = 26,
  MapNo = 3,
  PosNo = 1
}
if CheckGameFlag(1826) == true and CheckGameFlag(1830) == false and CheckGameFlag(1829) == true and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -8.991,
    Y = 0.0078,
    Z = -8.3858,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub03/sub_0087l.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1826,
    DisableFlag = 1830
  }
end
if CheckGameFlag(1826) == true and CheckGameFlag(1830) == false and CheckGameFlag(1829) == false and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -8.991,
    Y = 0.0078,
    Z = -8.3858,
    Radius = 1.8,
    Action = 2,
    Script = "/script/sub03/sub_0087g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1826,
    DisableFlag = 1830
  }
end
if CheckGameFlag(959) == true and CheckGameFlag(962) == false and (GetJobLevel(0) >= 20 and GetJob(0) == 4 or GetJob(0) == 11) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -8.991,
    Y = 0.0078,
    Z = -8.3858,
    Radius = 2,
    Action = 2,
    Script = "/script/sub01/sub_0049g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 959,
    DisableFlag = 962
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
  X = 11.7,
  Y = 0.0078,
  Z = -10.95
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
SetFieldBgmNo(8)
