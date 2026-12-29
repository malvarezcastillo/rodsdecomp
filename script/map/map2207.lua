local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
if GetGameProgress() >= 800 then
  MapInfo.PopPos = {}
  MapInfo.PopEnmInfo = {}
  MapInfo.PopAreaInfo = {}
end
MapInfo.Camera.X0 = -5.05
MapInfo.Camera.Z0 = 15
MapInfo.Camera.X1 = 5.05
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.3,
  Y0 = -2,
  Z0 = 11,
  X1 = -5.1,
  Y1 = 2,
  Z1 = 14,
  Action = 0,
  MapType = 22,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.3,
  Y0 = -2,
  Z0 = 11,
  X1 = 5.1,
  Y1 = 2,
  Z1 = 14,
  Action = 0,
  MapType = 22,
  MapNo = 8,
  PosNo = -1
}
if GetGameProgress() <= 700 or GetGameProgress() >= 900 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0,
    Y = 0.2678,
    Z = 6.5,
    Radius = 0.2,
    Action = 1,
    MapType = 94,
    MapNo = 0,
    PosNo = 0
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8,
  Y = 0.0078,
  Z = -5.8
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
if GetGameProgress() >= 800 then
  local1 = 0
  if CheckGameFlag(164) == false then
    local1 = local1 + 1
    MapInfo.FixNpcInfo[local1] = {
      ID = 58,
      Size = 2,
      Attr = 2,
      ScriptName = "/script/event/tre2207.lbn",
      X = -0.0112,
      Y = 0.0078,
      Z = 10.322
    }
  end
  MapInfo.FixNpcInfoNum = local1
  local1 = 1
  MapInfo.PopPos[local1] = {
    X = -3.571,
    Y = 0.0078,
    Z = 12.7024
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -0.0933,
    Y = 0.0078,
    Z = 11.2925
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -0.0933,
    Y = 0.0078,
    Z = 8.7546
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -1.8792,
    Y = 0.0078,
    Z = 7.2507
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 2.2566,
    Y = 0.0078,
    Z = 7.2507
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 3.6665,
    Y = 0.0078,
    Z = 12.7964
  }
  MapInfo.PopPosNum = local1
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 20}
  MapInfo.PopEnmNum = local1
  MapInfo.PopNum = 3
  MapInfo.PopTime = 8
end
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
if GetGameProgress() == 1300 then
  SetFieldBgmNo(1)
else
  SetFieldBgmNo(8)
end
