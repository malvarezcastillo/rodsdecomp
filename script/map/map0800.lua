local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -21.5
MapInfo.Camera.Z0 = -17.8
MapInfo.Camera.X1 = -7.5
MapInfo.Camera.Z1 = -3.6999999999999997
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -17,
  Y0 = -2,
  Z0 = -3.5999999999999996,
  X1 = -15,
  Y1 = 2,
  Z1 = -3.4,
  Action = 0,
  MapType = 8,
  MapNo = 1,
  PosNo = -1
}
if CheckGameFlag(1914) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -20.7012,
    Y = 0.6,
    Z = -9.35,
    Radius = 0.3,
    Action = 1,
    MapType = 14,
    MapNo = 5,
    PosNo = 3
  }
end
if GetGameProgress() == 302 and CheckGameFlag(1914) == false and CheckGameFlag(1913) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -19.1,
    Y = 0.5078,
    Z = -9.6304,
    Radius = 1.3,
    Action = 2,
    Script = "/script/sub00/sub_0020d.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = -1,
    DisableFlag = -1
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -15,
  Y = 0.2,
  Z = -16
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
  X = 9.4,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(113) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre0800.lbn",
    X = -8.6416,
    Y = 1.5078,
    Z = -8.2371
  }
end
if GetGameProgress() == 302 and CheckGameFlag(1914) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 56,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0020a.lbn",
    X = -19.1,
    Y = 0.5078,
    Z = -9.6304
  }
end
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(1914) == true and GetGameProgress() >= 302 then
  RegistFieldStartScript("/script/event/dispoff_gef_1.lbn")
end
local1 = 1
MapInfo.PopPos[local1] = {
  X = -9.8655,
  Y = 0.5078,
  Z = -15.1731
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -17.0432,
  Y = 0.5078,
  Z = -12.828
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -18.3835,
  Y = 0.5078,
  Z = -9.4695
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -15.6377,
  Y = 0.5078,
  Z = -7.2783
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10.5476,
  Y = 1.5078,
  Z = -8.571
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 27}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 28}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 30}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 2
SetFieldBgmNo(5)
