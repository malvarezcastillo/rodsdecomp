local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -13
MapInfo.Camera.Z0 = -0.3
MapInfo.Camera.X1 = 0.1
MapInfo.Camera.Z1 = 13
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -13,
  Y0 = -2,
  Z0 = -0.2,
  X1 = 0,
  Y1 = 2,
  Z1 = -0.4,
  Action = 0,
  MapType = 12,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.2,
  Y0 = -2,
  Z0 = 0,
  X1 = 0.4,
  Y1 = 2,
  Z1 = 13,
  Action = 0,
  MapType = 12,
  MapNo = 3,
  PosNo = -1
}
if CheckGameFlag(1903) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -3,
    Y = 0.0078,
    Z = 11,
    Radius = 0.2,
    Action = 1,
    MapType = 90,
    MapNo = 0,
    PosNo = 0
  }
end
if CheckGameFlag(452) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -10.459,
    Y = 0.0078,
    Z = 10.7,
    Radius = 0.2,
    Action = 1,
    MapType = 8,
    MapNo = 6,
    PosNo = 4
  }
end
if CheckGameFlag(73) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = 0,
    Y0 = -2,
    Z0 = 0,
    X1 = 0.2,
    Y1 = 2,
    Z1 = 13,
    Action = 2,
    Script = "/script/event/evt_0228.lbn",
    GameProgL = 206,
    GameProgH = 206,
    EnableFlag = 35,
    DisableFlag = -1
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -2.7566,
  Y = 0.0078,
  Z = 9.998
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
  X = 0.0359,
  Y = 1.0078,
  Z = -11.238199999999999
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 19.296,
  Y = 0.0078,
  Z = -10.1
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(111) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1202.lbn",
    X = -6,
    Y = 0.5078,
    Z = 4.8435
  }
end
if CheckGameFlag(1900) == true and CheckGameFlag(1903) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 28,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0005c.lbn",
    X = -3.36,
    Y = 0.0078,
    Z = 10.97,
    Rot = 2
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -10.6914,
  Y = 0.5078,
  Z = 2.436
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.176,
  Y = 0.0078,
  Z = 3.3933
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.4187,
  Y = 0.0078,
  Z = 6.3906
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.1423,
  Y = 0.0078,
  Z = 8.2776
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.1323,
  Y = 0.0078,
  Z = 7.3179
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 0}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 5
MapInfo.PopTime = 3
if GetGameProgress() == 206 and CheckGameFlag(74) == false then
  RegistFieldStartScript("/script/event/evt_0227.lbn")
  OnGameFlag(87)
elseif CheckGameFlag(1903) == true then
  RegistFieldStartScript("/script/event/dispoff_pro_1.lbn")
elseif CheckGameFlag(87) == false then
  OnGameFlag(87)
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
SetFieldBgmNo(5)
