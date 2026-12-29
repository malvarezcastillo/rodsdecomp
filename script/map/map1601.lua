local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5
MapInfo.Camera.Z0 = -14
MapInfo.Camera.X1 = 5
MapInfo.Camera.Z1 = -5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.1,
  Y0 = -2.5,
  Z0 = -11,
  X1 = -5.3,
  Y1 = 2.5,
  Z1 = -5.5,
  Action = 0,
  MapType = 16,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.1,
  Y0 = -2.5,
  Z0 = -10.5,
  X1 = 5.3,
  Y1 = 2.5,
  Z1 = -4.5,
  Action = 0,
  MapType = 16,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.5,
  Y0 = -2.5,
  Z0 = -4.9,
  X1 = -2,
  Y1 = 2.5,
  Z1 = -4.7,
  Action = 0,
  MapType = 16,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3,
  Y0 = -2.5,
  Z0 = -4.9,
  X1 = 4.5,
  Y1 = 2.5,
  Z1 = -4.7,
  Action = 0,
  MapType = 16,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.8042,
  Y = 2.0078,
  Z = -12.8047,
  Radius = 0.2,
  Action = 1,
  MapType = 93,
  MapNo = 0,
  PosNo = 0
}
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
  X = -5,
  Y = 0.0078,
  Z = 14.8
}
MapInfo.PosNum = local1
if GetGameProgress() == 602 and CheckGameFlag(19) == false then
  RegistFieldStartScript("/script/event/evt_0604.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
if CheckGameFlag(580) == true then
  OnGameFlag(584)
end
local1 = 0
MapInfo.FixNpcInfoNum = local1
local1 = 0
if GetGameProgress() == 602 and CheckGameFlag(19) == false then
  MapInfo.PopPosNum = local1
else
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -2.4216,
    Y = 2.0078,
    Z = -9.406
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -0.8237,
    Y = 2.0078,
    Z = -11.2859
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2.4661,
    Y = 2.0078,
    Z = -10.158
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 3.3123,
    Y = 1.5078,
    Z = -6.9563
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2.4663,
    Y = 1.5078,
    Z = -5.9224
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -1.376,
    Y = 1.5078,
    Z = -6.7048
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -4.2866,
    Y = 1.5078,
    Z = -6.9644
  }
  MapInfo.PopPosNum = local1
end
local1 = 0
if GetGameProgress() == 602 and CheckGameFlag(19) == false then
  MapInfo.PopEnmNum = local1
else
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 24}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 45}
  MapInfo.PopEnmNum = local1
end
if GetGameProgress() == 602 and CheckGameFlag(19) == false then
else
  MapInfo.PopNum = 3
  MapInfo.PopTime = 8
end
SetFieldBgmNo(6)
