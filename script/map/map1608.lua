local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5
MapInfo.Camera.Z0 = 4.8
MapInfo.Camera.X1 = 14
MapInfo.Camera.Z1 = 14
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6,
  Y0 = -2.5,
  Z0 = 4.9,
  X1 = 9.5,
  Y1 = 2.5,
  Z1 = 4.7,
  Action = 0,
  MapType = 16,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.9,
  Y0 = -2.5,
  Z0 = 5,
  X1 = 4.7,
  Y1 = 2.5,
  Z1 = 15,
  Action = 0,
  MapType = 16,
  MapNo = 7,
  PosNo = -1
}
if GetGameProgress() == 602 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 7.6,
    Y = 0.5078,
    Z = 5.7,
    Radius = 1.5,
    Action = 2,
    Script = "/script/event/evt_0605.lbn",
    GameProgL = 602,
    GameProgH = 602,
    EnableFlag = -1,
    DisableFlag = 20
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
local1 = 0
if CheckGameFlag(161) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1608.lbn",
    X = 12.0237,
    Y = 0.0078,
    Z = 11.7234
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 0
if GetGameProgress() == 602 then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 7.5188,
    Y = 0.5078,
    Z = 6.697
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 11.0999,
    Y = 0.0078,
    Z = 11.0071
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 7.7161,
    Y = 0.0078,
    Z = 10.5371
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 602 then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 63}
  MapInfo.PopEnmNum = local1
end
if GetGameProgress() == 602 then
else
  MapInfo.PopNum = 3
  MapInfo.PopTime = 10
end
SetFieldBgmNo(6)
