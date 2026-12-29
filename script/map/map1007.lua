local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.6
MapInfo.Camera.Z0 = 6.2
MapInfo.Camera.X1 = 6.6
MapInfo.Camera.Z1 = 20
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.7,
  Y0 = -2,
  Z0 = 6.5,
  X1 = -6.9,
  Y1 = 2,
  Z1 = 20,
  Action = 0,
  MapType = 10,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.5,
  Y0 = -2,
  Z0 = 6.3,
  X1 = 6.5,
  Y1 = 2,
  Z1 = 6.1,
  Action = 0,
  MapType = 10,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.7,
  Y0 = -2,
  Z0 = 6.5,
  X1 = 6.9,
  Y1 = 2,
  Z1 = 20,
  Action = 0,
  MapType = 10,
  MapNo = 8,
  PosNo = -1
}
if GetGameProgress() == 404 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0.78,
    Y = 0.5078,
    Z = 15.67,
    Radius = 5,
    Action = 2,
    Script = "/script/event/evt_0407.lbn",
    GameProgL = 404,
    GameProgH = 404,
    EnableFlag = -1,
    DisableFlag = 13
  }
end
if CheckGameFlag(653) == true and CheckGameFlag(656) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -3.0535,
    Y = 0.5078,
    Z = 12.3865,
    Radius = 2.5,
    Action = 2,
    Script = "/script/sub04/sub_0106g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 653,
    DisableFlag = 656
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.2,
  Z = 18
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
local1 = 0
if CheckGameFlag(146) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1007.lbn",
    X = 0.2229,
    Y = 0.5078,
    Z = 8.8794
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 0
if GetGameProgress() == 404 then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -2.4529,
    Y = 0.5078,
    Z = 12.593
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2.8108,
    Y = 0.5078,
    Z = 11.9351
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 3.3748,
    Y = 0.5078,
    Z = 14.3789
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 404 then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 11}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 56}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 38}
  MapInfo.PopEnmNum = local1
end
if GetGameProgress() == 404 then
else
  MapInfo.PopNum = 3
  MapInfo.PopTime = 1
end
if CheckGameFlag(1411) == true and CheckGameFlag(1412) == false and CheckGameFlag(1413) == false then
  RegistFieldStartScript("/script/sub02/sub_0066c.lbn")
end
if CheckGameFlag(1949) == true then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(5)
end
