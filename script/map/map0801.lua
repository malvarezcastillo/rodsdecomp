local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -20.5
MapInfo.Camera.Z0 = -4.3
MapInfo.Camera.X1 = -6.85
MapInfo.Camera.Z1 = 8.6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -18,
  Y0 = -2,
  Z0 = -4.2,
  X1 = -14,
  Y1 = 2,
  Z1 = -4.4,
  Action = 0,
  MapType = 8,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.8,
  Y0 = -2,
  Z0 = 0,
  X1 = -6.6,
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
  X0 = -20.5,
  Y0 = -2,
  Z0 = 8.7,
  X1 = -7,
  Y1 = 2,
  Z1 = 8.9,
  Action = 0,
  MapType = 8,
  MapNo = 2,
  PosNo = -1
}
if CheckGameFlag(1501) == true and CheckGameFlag(1504) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true and GetChrType(2) == -1 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -13.983,
    Y = 0.0078,
    Z = 1.7842,
    Radius = 2,
    Action = 2,
    Script = "/script/sub03/sub_0071g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1501,
    DisableFlag = 1504
  }
end
if CheckGameFlag(799) == true and CheckGameFlag(804) == false and (GetJobLevel(0) > 20 and GetJob(0) == 2 or GetJob(0) == 9) then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -10.5618,
    Y = 0.0078,
    Z = 3.2917,
    Radius = 2,
    Action = 2,
    Script = "/script/sub01/sub_0041g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 799,
    DisableFlag = 804
  }
end
if CheckGameFlag(980) == true and CheckGameFlag(985) == false and SearchPartyMember(4) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -13.983,
    Y = 0.0078,
    Z = 1.7842,
    Radius = 2,
    Action = 2,
    Script = "/script/sub02/sub_0051h.lbn",
    GameProgL = -1,
    GameProgH = 9999,
    EnableFlag = 980,
    DisableFlag = 985
  }
end
if CheckGameFlag(989) == true and CheckGameFlag(993) == false and SearchPartyMember(4) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -13.983,
    Y = 0.0078,
    Z = 1.7842,
    Radius = 2,
    Action = 2,
    Script = "/script/sub02/sub_0052h.lbn",
    GameProgL = -1,
    GameProgH = 9999,
    EnableFlag = 989,
    DisableFlag = 993
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -15,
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
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -15.6086,
  Y = 0.0078,
  Z = -0.7056
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10.4285,
  Y = 0.0078,
  Z = -1.4326
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -15.2749,
  Y = 0.0078,
  Z = 4.2727
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.4211,
  Y = 0.0078,
  Z = 2.7688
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
MapInfo.PopEnmInfo[local1] = {ID = 2}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 3
SetFieldBgmNo(5)
