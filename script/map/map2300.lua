local local1 = 8
local local2 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 1000
local2 = local2 + 1
MapInfo.Area[local2] = {
  Type = 0,
  X = 0,
  Y = 0.0078,
  Z = -4,
  Radius = 0.2,
  Action = 1,
  MapType = 22,
  MapNo = 0,
  PosNo = 2
}
if CheckGameFlag(303) == false then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = -1.75,
    Y = 0.0078,
    Z = -0.75,
    Radius = 0.2,
    Action = 1,
    MapType = 23,
    MapNo = 1,
    PosNo = 4
  }
end
if CheckGameFlag(304) == false then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = -3.75,
    Y = 0.0078,
    Z = 1,
    Radius = 0.2,
    Action = 1,
    MapType = 23,
    MapNo = 2,
    PosNo = 5
  }
end
if CheckGameFlag(305) == false then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = -1.75,
    Y = 0.0078,
    Z = 3,
    Radius = 0.2,
    Action = 1,
    MapType = 23,
    MapNo = 3,
    PosNo = 6
  }
end
if CheckGameFlag(306) == false then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = 1.75,
    Y = 0.0078,
    Z = -0.75,
    Radius = 0.2,
    Action = 1,
    MapType = 23,
    MapNo = 4,
    PosNo = 7
  }
end
if CheckGameFlag(307) == false then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = 3.75,
    Y = 0.0078,
    Z = 1,
    Radius = 0.2,
    Action = 1,
    MapType = 23,
    MapNo = 5,
    PosNo = 8
  }
end
if CheckGameFlag(308) == false then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = 1.75,
    Y = 0.0078,
    Z = 3,
    Radius = 0.2,
    Action = 1,
    MapType = 23,
    MapNo = 6,
    PosNo = 9
  }
end
if CheckGameFlag(303) == true and CheckGameFlag(304) == true and CheckGameFlag(305) == true and CheckGameFlag(306) == true and CheckGameFlag(307) == true and CheckGameFlag(308) == true or GetGameProgress() >= 900 then
  local2 = local2 + 1
  MapInfo.Area[local2] = {
    Type = 0,
    X = 0,
    Y = 0.0078,
    Z = 1.4,
    Radius = 0.2,
    Action = 1,
    MapType = 24,
    MapNo = 5,
    PosNo = 10
  }
end
MapInfo.AreaNum = local2
local2 = 1
MapInfo.Pos[local2] = {
  X = 0,
  Y = 1,
  Z = 0
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = 3,
  Y = 1,
  Z = 3
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = -11,
  Y = 0.0078,
  Z = -13.7
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = -9,
  Y = 0.0078,
  Z = -3.5
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = -9,
  Y = 0.0078,
  Z = 3.5
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = -9,
  Y = 0.0078,
  Z = 10.5
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = 9,
  Y = 0.0078,
  Z = -3.5
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = 9,
  Y = 0.0078,
  Z = 3.5
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = 9,
  Y = 0.0078,
  Z = 10.5
}
local2 = local2 + 1
MapInfo.Pos[local2] = {
  X = 0,
  Y = 0.2578,
  Z = 1.5
}
MapInfo.PosNum = local2
local2 = 0
if CheckGameFlag(170) == false then
  local2 = local2 + 1
  MapInfo.FixNpcInfo[local2] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2304.lbn",
    X = 0.009277,
    Y = 0.0078,
    Z = 2.949951
  }
end
MapInfo.FixNpcInfoNum = local2
MapInfo.SurroundEffect = {
  {
    EfcID = 152,
    EfcPosX = -0.48,
    EfcPosY = 0.05,
    EfcPosZ = 0.81,
    EnableFlag = 58
  },
  {
    EfcID = 151,
    EfcPosX = -0.48,
    EfcPosY = 0.05,
    EfcPosZ = 0.81,
    EnableFlag = 303
  },
  {
    EfcID = 152,
    EfcPosX = -0.78,
    EfcPosY = 0.05,
    EfcPosZ = 1.47,
    EnableFlag = 59
  },
  {
    EfcID = 151,
    EfcPosX = -0.78,
    EfcPosY = 0.05,
    EfcPosZ = 1.47,
    EnableFlag = 304
  },
  {
    EfcID = 152,
    EfcPosX = -0.48,
    EfcPosY = 0.05,
    EfcPosZ = 2.13,
    EnableFlag = 60
  },
  {
    EfcID = 151,
    EfcPosX = -0.48,
    EfcPosY = 0.05,
    EfcPosZ = 2.13,
    EnableFlag = 305
  },
  {
    EfcID = 152,
    EfcPosX = 0.48,
    EfcPosY = 0.05,
    EfcPosZ = 0.81,
    EnableFlag = 61
  },
  {
    EfcID = 151,
    EfcPosX = 0.48,
    EfcPosY = 0.05,
    EfcPosZ = 0.81,
    EnableFlag = 306
  },
  {
    EfcID = 152,
    EfcPosX = 0.78,
    EfcPosY = 0.05,
    EfcPosZ = 1.47,
    EnableFlag = 62
  },
  {
    EfcID = 151,
    EfcPosX = 0.78,
    EfcPosY = 0.05,
    EfcPosZ = 1.47,
    EnableFlag = 307
  },
  {
    EfcID = 152,
    EfcPosX = 0.48,
    EfcPosY = 0.05,
    EfcPosZ = 2.13,
    EnableFlag = 63
  },
  {
    EfcID = 151,
    EfcPosX = 0.48,
    EfcPosY = 0.05,
    EfcPosZ = 2.13,
    EnableFlag = 308
  }
}
MapInfo.EfcNum = 12
if GetGameProgress() == 802 and CheckGameFlag(303) == false then
  RegistFieldStartScript("/script/event/evt_0812.lbn")
elseif GetGameProgress() == 802 and CheckGameFlag(303) == true and CheckGameFlag(304) == true and CheckGameFlag(69) == false or GetGameProgress() == 802 and CheckGameFlag(303) == true and CheckGameFlag(305) == true and CheckGameFlag(69) == false or GetGameProgress() == 802 and CheckGameFlag(303) == true and CheckGameFlag(306) == true and CheckGameFlag(69) == false or GetGameProgress() == 802 and CheckGameFlag(303) == true and CheckGameFlag(307) == true and CheckGameFlag(69) == false or GetGameProgress() == 802 and CheckGameFlag(303) == true and CheckGameFlag(308) == true and CheckGameFlag(69) == false then
  RegistFieldStartScript("/script/event/evt_0815.lbn")
  local1 = 12
elseif GetGameProgress() == 802 and CheckGameFlag(303) == true and CheckGameFlag(304) == true and CheckGameFlag(305) == true and CheckGameFlag(306) == true and CheckGameFlag(307) == true and CheckGameFlag(308) == true and CheckGameFlag(70) == false then
  RegistFieldStartScript("/script/event/evt_0816.lbn")
  local1 = 12
end
SetFieldBgmNo(local1)
