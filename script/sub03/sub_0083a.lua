local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 12 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 3 or GetChrType(2) ~= -1 and GetJob(2) == 12 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false and GetChrType(2) ~= 3 then
  local1 = true
end
if CheckGameFlag(1742) == true and CheckGameFlag(1744) == false then
  OffGameFlag(1741)
  OffGameFlag(1743)
  OffGameFlag(1748)
  OnGameFlag(1744)
end
if CheckGameFlag(1744) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 83 then
    ChangeScript("/script/sub03/sub_0083d.lbn")
    return
  elseif CheckGameFlag(1743) == true and CheckGameFlag(1741) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0083b.lbn")
    return
  elseif CheckGameFlag(1740) == true and CheckGameFlag(1741) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0083b.lbn")
    return
  elseif CheckGameFlag(1741) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0083d.lbn")
    return
  elseif CheckGameFlag(1748) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0083k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0083d.lbn")
      return
    end
  elseif CheckGameFlag(1740) == true and CheckGameFlag(1741) == true then
    ChangeScript("/script/sub03/sub_0083d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0083i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0083b.lbn")
    return
  end
elseif CheckGameFlag(1742) == true then
  ChangeScript("/script/sub03/sub_0083b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 83 then
  ChangeScript("/script/sub03/sub_0083d.lbn")
  return
elseif CheckGameFlag(1743) == true and CheckGameFlag(1741) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0083f.lbn")
  return
elseif CheckGameFlag(1740) == true and CheckGameFlag(1741) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0083f.lbn")
  return
elseif CheckGameFlag(1741) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0083d.lbn")
  return
elseif CheckGameFlag(1748) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0083c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0083d.lbn")
    return
  end
elseif CheckGameFlag(1740) == true and CheckGameFlag(1741) == true then
  ChangeScript("/script/sub03/sub_0083d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub03/sub_0083e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0083f.lbn")
  return
end
