local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -5.2
MapInfo.Camera.X1 = -4.95
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = -5.1,
  X1 = -5,
  Y1 = 2,
  Z1 = -5.3,
  Action = 0,
  MapType = 21,
  MapNo = 0,
  PosNo = -1
}
if GetGameProgress() == 401 and CheckGameFlag(75) == true and CheckGameFlag(77) == false then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -4.9,
    Y0 = -2,
    Z0 = 5,
    X1 = -4.7,
    Y1 = 2,
    Z1 = -5,
    Action = 2,
    Script = "/script/event/evt_0437.lbn",
    GameProgL = 401,
    GameProgH = 401,
    EnableFlag = -1,
    DisableFlag = -1
  }
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -15,
    Y0 = -2,
    Z0 = 5.1,
    X1 = -5,
    Y1 = 2,
    Z1 = 5.3,
    Action = 2,
    Script = "/script/event/evt_0437.lbn",
    GameProgL = 401,
    GameProgH = 401,
    EnableFlag = -1,
    DisableFlag = -1
  }
else
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -4.9,
    Y0 = -2,
    Z0 = -5,
    X1 = -4.7,
    Y1 = 2,
    Z1 = 5,
    Action = 0,
    MapType = 21,
    MapNo = 4,
    PosNo = -1
  }
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -15,
    Y0 = -2,
    Z0 = 5.1,
    X1 = -5,
    Y1 = 2,
    Z1 = 5.3,
    Action = 0,
    MapType = 21,
    MapNo = 6,
    PosNo = -1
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
if GetGameProgress() >= 800 and CheckGameFlag(543) == true and CheckGameFlag(544) == false then
  RegistFieldStartScript("/script/sub00/sub_0020e.lbn")
elseif GetGameProgress() == 401 and CheckGameFlag(75) == true and CheckGameFlag(76) == false then
  RegistFieldStartScript("/script/event/evt_0432.lbn")
end
local1 = 1
MapInfo.PopPos[local1] = {
  X = -12.6,
  Y = 0.0078,
  Z = -1.7
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.5,
  Y = 0.0078,
  Z = -2.1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10.8,
  Y = 0.0078,
  Z = 1.7
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.6,
  Y = 0.0078,
  Z = 1.7
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = -10.24,
    EfcPosY = 0.38,
    EfcPosZ = -4.47,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -10.24,
    EfcPosY = 0.38,
    EfcPosZ = 4.47,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
SetFieldBgmNo(4)
