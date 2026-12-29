local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -19
MapInfo.Camera.Z0 = -8
MapInfo.Camera.X1 = -8.4
MapInfo.Camera.Z1 = 7.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.3,
  Y0 = -2,
  Z0 = 0,
  X1 = -8.1,
  Y1 = 2,
  Z1 = 7,
  Action = 0,
  MapType = 28,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -16,
  Y0 = -2,
  Z0 = 7.2,
  X1 = -11,
  Y1 = 2,
  Z1 = 7.4,
  Action = 0,
  MapType = 28,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -16,
  Y = 0.5078,
  Z = -5,
  Radius = 1.5,
  Action = 2,
  Script = "/script/event/evt_0510.lbn",
  GameProgL = 501,
  GameProgH = 501,
  EnableFlag = -1,
  DisableFlag = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -14,
  Y = 0,
  Z = -1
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(195) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2804.lbn",
    X = -10.0496,
    Y = 0.0078,
    Z = -4.5796
  }
end
if CheckGameFlag(112) == false and CheckGameFlag(614) == true and CheckGameFlag(615) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "TREASURE",
    TreasureType = 1,
    TreasureID = 13,
    TreasureNum = 1,
    TreasureFlag = 112,
    X = -10.1948,
    Y = 0.0078,
    Z = -4.6438
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 0
if GetGameProgress() == 408 then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -14.8481,
    Y = 0.0078,
    Z = -4.2832
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -12.1172,
    Y = 0.0078,
    Z = -2.6074
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -15.125,
    Y = 0.0078,
    Z = -1.4795
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -13.5271,
    Y = 0.0078,
    Z = 1.0583
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -12.3052,
    Y = 0.0078,
    Z = 4.4421
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 408 then
  MapInfo.PopEnmNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 12}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
  MapInfo.PopEnmNum = local1
end
local1 = 0
if GetGameProgress() == 408 then
else
  MapInfo.PopNum = 2
  MapInfo.PopTime = 7
end
SetFieldBgmNo(4)
