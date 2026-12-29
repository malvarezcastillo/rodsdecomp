local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.9
MapInfo.Camera.Z0 = 3.7
MapInfo.Camera.X1 = 12.2
MapInfo.Camera.Z1 = 12.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4,
  Y0 = 0,
  Z0 = 3.8,
  X1 = 12,
  Y1 = 2,
  Z1 = 3.6,
  Action = 0,
  MapType = 15,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.8,
  Y0 = 0,
  Z0 = 4,
  X1 = 3.6,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 15,
  MapNo = 7,
  PosNo = -1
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
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(122) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1508.lbn",
    X = 4.8457,
    Y = 0.5078,
    Z = 6.6069
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 7.4158,
  Y = 0.0078,
  Z = 6.4878
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.1855,
  Y = 0.0078,
  Z = 8.718
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.7036,
  Y = 0.5078,
  Z = 5.7068
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 41}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(6)
