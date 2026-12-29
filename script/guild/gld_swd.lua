if GetJob(0) == 1 then
  ChangeScript("/script/guild/gld_jobchg_kng.lbn")
  return
elseif GetJob(0) == 8 then
  ChangeScript("/script/guild/gld_limit_kng.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_swd.lbn")
  return
end
