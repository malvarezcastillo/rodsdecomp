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
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -17
MapInfo.Camera.X1 = 7
MapInfo.Camera.Z1 = -4.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -10,
  Y0 = -2,
  Z0 = -4.8,
  X1 = -12.5,
  Y1 = 2,
  Z1 = -4.6,
  Action = 0,
  MapType = 22,
  MapNo = 3,
  PosNo = -1
}
if GetGameProgress() >= 800 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -11,
    Y = 0.0078,
    Z = -14.2,
    Radius = 0.2,
    Action = 1,
    MapType = 23,
    MapNo = 0,
    PosNo = 1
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
  X = 0,
  Y = 0.0078,
  Z = -3.5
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
  if CheckGameFlag(162) == false then
    local1 = local1 + 1
    MapInfo.FixNpcInfo[local1] = {
      ID = 58,
      Size = 2,
      Attr = 2,
      ScriptName = "/script/event/tre2200.lbn",
      X = -13.7202,
      Y = 0.0078,
      Z = -13.9697
    }
  end
  MapInfo.FixNpcInfoNum = local1
  local1 = 1
  MapInfo.PopPos[local1] = {
    X = -12.0645,
    Y = 0.0078,
    Z = -12.9094
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -8.3987,
    Y = 0.0078,
    Z = -12.9094
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -8.3987,
    Y = 0.0078,
    Z = -7.3638
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -12.2524,
    Y = 0.0078,
    Z = -7.3638
  }
  MapInfo.PopPosNum = local1
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 20}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 22}
  MapInfo.PopEnmNum = local1
  MapInfo.PopNum = 3
  MapInfo.PopTime = 10
end
SetFieldBgmNo(8)
